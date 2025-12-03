#include "Metrics.h"
#include <fstream>
#include <iostream>

void Metrics::saveCommunitiesToCSV(
    const std::unordered_map<int, int> &labels,
    const std::string &filename)
{
    std::ofstream fout(filename);
    if (!fout.is_open()) {
        std::cerr << "❌ Error: Unable to open " << filename << " for writing.\n";
        return;
    }

    fout << "node,label\n";
    for (const auto &pair : labels)
        fout << pair.first << "," << pair.second << "\n";

    fout.close();
    std::cout << "✅ CSV file created: " << filename << std::endl;
}
