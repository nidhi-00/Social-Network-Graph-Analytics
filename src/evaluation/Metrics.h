#ifndef METRICS_H
#define METRICS_H

#include <unordered_map>
#include <string>
#include "../core/Graph.h"

class Metrics {
public:
    static void saveCommunitiesToCSV(
        const std::unordered_map<int, int> &labels,
        const std::string &filename);
};

#endif
