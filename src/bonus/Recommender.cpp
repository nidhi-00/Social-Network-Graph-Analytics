#include "bonus/Recommender.h"
#include <algorithm>
#include <cmath>
#include <fstream>
#include <iostream>
#include <numeric>
#include <random>
#include <unordered_map>
#include <unordered_set>

using namespace std;

namespace {

static vector<pair<int,int>> uniqueUndirectedEdges(const Graph& g) {
    const int n = g.getNumNodes();
    vector<pair<int,int>> edges;
    edges.reserve((size_t)g.getNumEdges());

    for (int u = 0; u < n; u++) {
        auto nbrs = g.getNeighbors(u);
        for (int v : nbrs) {
            if (u < v) edges.push_back({u, v});
        }
    }
    return edges;
}

static vector<vector<int>> buildIncoming(const Graph& g, int n) {
    vector<vector<int>> incoming(n);
    for (int u = 0; u < n; u++) {
        auto nbrs = g.getNeighbors(u);
        for (int v : nbrs) if (v >= 0 && v < n) incoming[v].push_back(u);
    }
    return incoming;
}

static vector<double> outDegree(const Graph& g, int n) {
    vector<double> out(n, 0.0);
    for (int u = 0; u < n; u++) out[u] = (double)g.getDegree(u);
    return out;
}

static vector<double> personalizedPR(
    const Graph& g,
    int seedNode,
    double alpha,
    int maxIters,
    double tol
) {
    const int n = g.getNumNodes();
    vector<double> r(n, 0.0), nxt(n, 0.0);

    if (seedNode < 0 || seedNode >= n || n == 0) return r;

    // teleport vector = e_seedNode
    r[seedNode] = 1.0;

    auto incoming = buildIncoming(g, n);
    auto out = outDegree(g, n);

    // r_{t+1} = alpha*e + (1-alpha)*P^T r_t
    const double d = (1.0 - alpha);

    for (int it = 0; it < maxIters; it++) {
        double dangling = 0.0;
        for (int u = 0; u < n; u++) if (out[u] <= 0.0) dangling += r[u];

        double l1 = 0.0;
        for (int v = 0; v < n; v++) {
            double s = 0.0;
            for (int u : incoming[v]) {
                if (out[u] > 0.0) s += r[u] / out[u];
            }
            // dangling mass distributed uniformly, plus restart
            nxt[v] = alpha * (v == seedNode ? 1.0 : 0.0) + d * (s + dangling / n);
            l1 += fabs(nxt[v] - r[v]);
        }
        r.swap(nxt);
        if (l1 < tol) break;
    }

    // normalize
    double sum = accumulate(r.begin(), r.end(), 0.0);
    if (sum > 0) for (double &x : r) x /= sum;
    return r;
}

static vector<pair<int,double>> topKFromScores(const vector<double>& score, int K, const unordered_set<int>& banned) {
    vector<pair<int,double>> items;
    items.reserve(score.size());
    for (int i = 0; i < (int)score.size(); i++) {
        if (banned.count(i)) continue;
        items.push_back({i, score[i]});
    }
    sort(items.begin(), items.end(), [](auto& a, auto& b){
        if (a.second != b.second) return a.second > b.second;
        return a.first < b.first;
    });
    if (K < (int)items.size()) items.resize(K);
    return items;
}

} // namespace

namespace Recommender {

vector<pair<int,double>> recommendCommonNeighbors(const Graph& g, int user, int topK, int maxCandidates) {
    const int n = g.getNumNodes();
    if (user < 0 || user >= n) return {};

    auto friends = g.getNeighbors(user);
    unordered_set<int> friendSet;
    friendSet.reserve(friends.size() * 2 + 8);
    friendSet.insert(user);
    for (int f : friends) friendSet.insert(f);

    unordered_map<int, int> score; // candidate -> common neighbor count
    score.reserve(1024);

    // friends-of-friends accumulation (fast CN)
    for (int f : friends) {
        auto nbrs = g.getNeighbors(f);
        for (int v : nbrs) {
            if (friendSet.count(v)) continue;
            score[v] += 1;
            if ((int)score.size() > maxCandidates) break;
        }
        if ((int)score.size() > maxCandidates) break;
    }

    vector<pair<int,double>> items;
    items.reserve(score.size());
    for (auto& kv : score) items.push_back({kv.first, (double)kv.second});

    sort(items.begin(), items.end(), [](auto& a, auto& b){
        if (a.second != b.second) return a.second > b.second;
        return a.first < b.first;
    });

    if (topK < (int)items.size()) items.resize(topK);
    return items;
}

vector<pair<int,double>> recommendPPR(
    const Graph& g,
    int user,
    int topK,
    double alpha,
    int maxIters,
    double tol
) {
    const int n = g.getNumNodes();
    if (user < 0 || user >= n) return {};

    // ban: self + existing friends
    unordered_set<int> banned;
    auto friends = g.getNeighbors(user);
    banned.reserve(friends.size() * 2 + 8);
    banned.insert(user);
    for (int f : friends) banned.insert(f);

    auto scores = personalizedPR(g, user, alpha, maxIters, tol);
    return topKFromScores(scores, topK, banned);
}

EvalResult evaluateHoldout(
    const Graph& full,
    const string& algo,
    int topK,
    double testFrac,
    unsigned seed,
    int maxUsers,
    double pprAlpha,
    int pprIters
) {
    EvalResult res;
    if (full.getNumNodes() == 0) return res;

    // NOTE: this assumes UNDIRECTED datasets for friend links (typical in this repo).
    // We'll build unique edges and split.
    auto edges = uniqueUndirectedEdges(full);

    mt19937 rng(seed);
    uniform_real_distribution<double> U(0.0, 1.0);

    vector<pair<int,int>> testEdges;
    testEdges.reserve(edges.size() / 10 + 1);

    Graph train = full;
    for (auto& e : edges) {
        if (U(rng) < testFrac) testEdges.push_back(e);
    }

    // remove test edges from train graph using Graph::removeEdge :contentReference[oaicite:3]{index=3} (API exists)
    for (auto& e : testEdges) train.removeEdge(e.first, e.second);

    // Build per-user test positives
    unordered_map<int, unordered_set<int>> testPos;
    testPos.reserve(testEdges.size() / 2 + 16);
    for (auto& e : testEdges) {
        testPos[e.first].insert(e.second);
        testPos[e.second].insert(e.first);
    }

    // choose users with at least 1 withheld edge
    vector<int> users;
    users.reserve(testPos.size());
    for (auto& kv : testPos) users.push_back(kv.first);
    shuffle(users.begin(), users.end(), rng);
    if (maxUsers > 0 && (int)users.size() > maxUsers) users.resize(maxUsers);

    long long hits = 0, predicted = 0, relevant = 0;

    for (int u : users) {
        auto it = testPos.find(u);
        if (it == testPos.end() || it->second.empty()) continue;

        vector<pair<int,double>> recs;
        if (algo == "cn") {
            recs = recommendCommonNeighbors(train, u, topK);
        } else if (algo == "ppr") {
            recs = recommendPPR(train, u, topK, pprAlpha, pprIters);
        } else {
            // unknown algo
            continue;
        }

        long long user_hits = 0;
        for (auto& p : recs) {
            if (it->second.count(p.first)) user_hits++;
        }

        hits += user_hits;
        predicted += (long long)recs.size();
        relevant += (long long)it->second.size();
        res.usersEvaluated++;
    }

    res.hits = hits;
    res.predicted = predicted;
    res.relevant = relevant;
    res.precision = (predicted > 0) ? (double)hits / (double)predicted : 0.0;
    res.recall = (relevant > 0) ? (double)hits / (double)relevant : 0.0;
    return res;
}

void compareAndExport(
    const Graph& g,
    const string& baseName,
    int topK,
    double testFrac,
    unsigned seed,
    int maxUsers
) {
    auto cn = evaluateHoldout(g, "cn", topK, testFrac, seed, maxUsers);
    auto ppr = evaluateHoldout(g, "ppr", topK, testFrac, seed, maxUsers, 0.15, 50);

    cout << "\n=== Recommender Compare (holdout) ===\n";
    cout << "Users evaluated: " << cn.usersEvaluated << "\n";
    cout << "CN : precision=" << cn.precision << " recall=" << cn.recall
         << " hits=" << cn.hits << " predicted=" << cn.predicted << " relevant=" << cn.relevant << "\n";
    cout << "PPR: precision=" << ppr.precision << " recall=" << ppr.recall
         << " hits=" << ppr.hits << " predicted=" << ppr.predicted << " relevant=" << ppr.relevant << "\n";

    ofstream out("results/tables/recommender_compare_" + baseName + ".csv");
    out << "algo,topK,testFrac,seed,maxUsers,usersEvaluated,hits,predicted,relevant,precision,recall\n";
    out << "cn," << topK << "," << testFrac << "," << seed << "," << maxUsers << ","
        << cn.usersEvaluated << "," << cn.hits << "," << cn.predicted << "," << cn.relevant << ","
        << cn.precision << "," << cn.recall << "\n";
    out << "ppr," << topK << "," << testFrac << "," << seed << "," << maxUsers << ","
        << ppr.usersEvaluated << "," << ppr.hits << "," << ppr.predicted << "," << ppr.relevant << ","
        << ppr.precision << "," << ppr.recall << "\n";
}

void ablateAndExport(
    const Graph& g,
    const string& baseName,
    double testFrac,
    unsigned seed,
    int maxUsers
) {
    ofstream out("results/tables/recommender_ablation_" + baseName + ".csv");
    out << "algo,setting,topK,testFrac,seed,maxUsers,usersEvaluated,precision,recall\n";

    cout << "\n=== Recommender Ablation ===\n";

    // CN: sweep K
    for (int k : {5, 10, 20, 50}) {
        auto r = evaluateHoldout(g, "cn", k, testFrac, seed, maxUsers);
        out << "cn,k=" << k << "," << k << "," << testFrac << "," << seed << "," << maxUsers << ","
            << r.usersEvaluated << "," << r.precision << "," << r.recall << "\n";
        cout << "CN  k=" << k << " precision=" << r.precision << " recall=" << r.recall << "\n";
    }

    // PPR: sweep alpha
    for (double alpha : {0.05, 0.10, 0.15, 0.20, 0.30}) {
        int k = 10;
        auto r = evaluateHoldout(g, "ppr", k, testFrac, seed, maxUsers, alpha, 50);
        out << "ppr,alpha=" << alpha << "," << k << "," << testFrac << "," << seed << "," << maxUsers << ","
            << r.usersEvaluated << "," << r.precision << "," << r.recall << "\n";
        cout << "PPR alpha=" << alpha << " precision=" << r.precision << " recall=" << r.recall << "\n";
    }
}

} // namespace Recommender
