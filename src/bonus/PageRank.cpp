#include "bonus/PageRank.h"

#include <algorithm>
#include <cmath>
#include <chrono>
#include <fstream>
#include <iostream>
#include <numeric>
#include <random>
#include <unordered_set>

using namespace std;

namespace {

static inline double nowMs() {
    using namespace std::chrono;
    return (double)duration_cast<microseconds>(steady_clock::now().time_since_epoch()).count() / 1000.0;
}

static void exportTopKCSV(const vector<pair<int,double>>& items, const string& path) {
    ofstream out(path);
    out << "rank,node,score\n";
    for (size_t i = 0; i < items.size(); i++) {
        out << (i+1) << "," << items[i].first << "," << items[i].second << "\n";
    }
}

static void exportVectorCSV(const vector<double>& score, const string& path) {
    ofstream out(path);
    out << "node,score\n";
    for (size_t i = 0; i < score.size(); i++) {
        out << i << "," << score[i] << "\n";
    }
}

static vector<vector<int>> buildIncoming(const Graph& g, int n) {
    vector<vector<int>> incoming(n);
    for (int u = 0; u < n; u++) {
        auto nbrs = g.getNeighbors(u);
        for (int v : nbrs) {
            if (v >= 0 && v < n) incoming[v].push_back(u);
        }
    }
    return incoming;
}

static vector<double> computeOutWeight(const Graph& g, int n, bool useWeights) {
    vector<double> outW(n, 0.0);
    for (int u = 0; u < n; u++) {
        auto nbrs = g.getNeighbors(u);
        if (!useWeights) {
            outW[u] = (double)nbrs.size();
        } else {
            double s = 0.0;
            for (int v : nbrs) s += g.getEdgeWeight(u, v);
            outW[u] = s;
        }
    }
    return outW;
}

static int overlapTopK(const vector<pair<int,double>>& a, const vector<pair<int,double>>& b) {
    unordered_set<int> A;
    for (auto& p : a) A.insert(p.first);
    int hit = 0;
    for (auto& p : b) if (A.count(p.first)) hit++;
    return hit;
}

} // namespace

namespace PageRank {

vector<pair<int,double>> topK(const vector<double>& score, int k) {
    vector<pair<int,double>> items;
    items.reserve(score.size());
    for (int i = 0; i < (int)score.size(); i++) items.push_back({i, score[i]});
    sort(items.begin(), items.end(), [](auto& a, auto& b){
        if (a.second != b.second) return a.second > b.second;
        return a.first < b.first;
    });
    if (k < (int)items.size()) items.resize(k);
    return items;
}

PRResult powerIteration(const Graph& g, double damping, int maxIters, double tol, bool useWeights) {
    PRResult res;
    const int n = g.getNumNodes();
    res.score.assign(n, 0.0);
    if (n <= 0) return res;

    double t0 = nowMs();

    auto incoming = buildIncoming(g, n);
    auto outW = computeOutWeight(g, n, useWeights);

    vector<double> pr(n, 1.0 / n), nxt(n, 0.0);

    for (int it = 0; it < maxIters; it++) {
        double dangling = 0.0;
        for (int u = 0; u < n; u++) if (outW[u] <= 0.0) dangling += pr[u];

        const double base = (1.0 - damping) / n;
        const double dang = damping * dangling / n;

        double l1 = 0.0;
        for (int v = 0; v < n; v++) {
            double s = 0.0;
            for (int u : incoming[v]) {
                if (outW[u] <= 0.0) continue;
                double w = useWeights ? g.getEdgeWeight(u, v) : 1.0;
                s += pr[u] * (w / outW[u]);
            }
            nxt[v] = base + dang + damping * s;
            l1 += fabs(nxt[v] - pr[v]);
        }

        pr.swap(nxt);
        res.iterations = it + 1;
        res.l1_delta = l1;

        if (l1 < tol) break;
    }

    // normalize (tiny drift can happen)
    double sum = accumulate(pr.begin(), pr.end(), 0.0);
    if (sum > 0) for (double &x : pr) x /= sum;

    res.score = std::move(pr);
    res.runtime_ms = nowMs() - t0;
    return res;
}

PRResult monteCarloRandomSurfer(
    const Graph& g,
    double damping,
    int stepsPerWalk,
    int walksPerNode,
    unsigned seed,
    bool useWeights
) {
    PRResult res;
    const int n = g.getNumNodes();
    res.score.assign(n, 0.0);
    if (n <= 0) return res;

    double t0 = nowMs();

    // Precompute neighbors + optional weights for roulette selection
    vector<vector<int>> nbr(n);
    vector<vector<double>> wts(n);
    vector<double> wsum(n, 0.0);

    for (int u = 0; u < n; u++) {
        nbr[u] = g.getNeighbors(u);
        if (useWeights) {
            wts[u].resize(nbr[u].size(), 1.0);
            double s = 0.0;
            for (size_t i = 0; i < nbr[u].size(); i++) {
                double w = g.getEdgeWeight(u, nbr[u][i]);
                if (w < 0) w = 0;
                wts[u][i] = w;
                s += w;
            }
            wsum[u] = s;
        }
    }

    mt19937 rng(seed);
    uniform_real_distribution<double> U(0.0, 1.0);
    uniform_int_distribution<int> pickNode(0, n - 1);

    vector<double> cnt(n, 0.0);
    long long totalSteps = 0;

    auto pickNeighbor = [&](int u)->int {
        if (nbr[u].empty()) return -1;
        if (!useWeights || wsum[u] <= 0.0) {
            uniform_int_distribution<int> pick(0, (int)nbr[u].size() - 1);
            return nbr[u][pick(rng)];
        }
        // roulette wheel
        double r = U(rng) * wsum[u];
        double acc = 0.0;
        for (size_t i = 0; i < nbr[u].size(); i++) {
            acc += wts[u][i];
            if (acc >= r) return nbr[u][i];
        }
        return nbr[u].back();
    };

    // Random surfer: with prob (1-d) teleport; else follow outgoing
    // If dangling: teleport
    for (int start = 0; start < n; start++) {
        for (int w = 0; w < walksPerNode; w++) {
            int cur = start;
            for (int step = 0; step < stepsPerWalk; step++) {
                cnt[cur] += 1.0;
                totalSteps++;

                double r = U(rng);
                if (r < (1.0 - damping) || nbr[cur].empty()) {
                    cur = pickNode(rng);
                } else {
                    int nx = pickNeighbor(cur);
                    cur = (nx >= 0 ? nx : pickNode(rng));
                }
            }
        }
    }

    if (totalSteps > 0) {
        for (int i = 0; i < n; i++) res.score[i] = cnt[i] / (double)totalSteps;
    }

    res.runtime_ms = nowMs() - t0;
    res.l1_delta = 0.0; // not meaningful for MC
    res.iterations = stepsPerWalk; // a proxy
    return res;
}

void compareAndExport(
    const Graph& g,
    const string& baseName,
    double damping,
    int maxIters,
    int stepsPerWalk,
    int walksPerNode,
    unsigned seed
) {
    auto p = powerIteration(g, damping, maxIters);
    auto m = monteCarloRandomSurfer(g, damping, stepsPerWalk, walksPerNode, seed);

    auto topP = topK(p.score, 20);
    auto topM = topK(m.score, 20);

    cout << "\n=== PageRank Compare ===\n";
    cout << "PowerIter: iters=" << p.iterations << " l1=" << p.l1_delta << " time(ms)=" << p.runtime_ms << "\n";
    cout << "MonteCarlo: steps=" << stepsPerWalk << " walksPerNode=" << walksPerNode << " time(ms)=" << m.runtime_ms << "\n";
    cout << "Top-20 overlap: " << overlapTopK(topP, topM) << "/20\n";

    exportVectorCSV(p.score, "results/tables/pagerank_power_" + baseName + ".csv");
    exportVectorCSV(m.score, "results/tables/pagerank_mc_" + baseName + ".csv");
    exportTopKCSV(topP, "results/tables/pagerank_power_top20_" + baseName + ".csv");
    exportTopKCSV(topM, "results/tables/pagerank_mc_top20_" + baseName + ".csv");

    ofstream out("results/tables/pagerank_compare_" + baseName + ".csv");
    out << "algo,damping,iters_or_steps,l1_delta,time_ms\n";
    out << "power," << damping << "," << p.iterations << "," << p.l1_delta << "," << p.runtime_ms << "\n";
    out << "mc," << damping << "," << stepsPerWalk << "," << 0.0 << "," << m.runtime_ms << "\n";
}

void ablateDampingAndExport(
    const Graph& g,
    const string& baseName,
    const vector<double>& dampings,
    int maxIters,
    int stepsPerWalk,
    int walksPerNode,
    unsigned seed
) {
    ofstream out("results/tables/pagerank_ablation_" + baseName + ".csv");
    out << "algo,damping,iters_or_steps,l1_delta,time_ms\n";

    cout << "\n=== PageRank Ablation (damping sweep) ===\n";
    for (double d : dampings) {
        auto p = powerIteration(g, d, maxIters);
        out << "power," << d << "," << p.iterations << "," << p.l1_delta << "," << p.runtime_ms << "\n";
        cout << "power d=" << d << " iters=" << p.iterations << " l1=" << p.l1_delta << " time(ms)=" << p.runtime_ms << "\n";

        auto m = monteCarloRandomSurfer(g, d, stepsPerWalk, walksPerNode, seed);
        out << "mc," << d << "," << stepsPerWalk << "," << 0.0 << "," << m.runtime_ms << "\n";
        cout << "mc    d=" << d << " steps=" << stepsPerWalk << " walksPerNode=" << walksPerNode << " time(ms)=" << m.runtime_ms << "\n";
    }
}

} // namespace PageRank
