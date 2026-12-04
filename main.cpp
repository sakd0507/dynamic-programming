// main.cpp
// Randomized Tetris: probability of winning, via dynamic programming.
// Reads input.txt, writes output.txt (formats as in the project handout).
#include <cstdio>
#include <fstream>
#include <iostream>

#include "column_dp.h"
#include "config_dp.h"

namespace {

// Configuration DP is used while the number of sorted boards stays below this
// bound; otherwise the polynomial column DP takes over.  Both are exact.
const double kMaxConfigStates = 2.0e6;

double solve(int width, int height, int lines) {
    if (sortedConfigCount(width, height) <= kMaxConfigStates) {
        return winProbabilityConfigDP(width, height, lines);
    }
    return winProbabilityColumnDP(width, height, lines);
}

}  // namespace

int main() {
    std::ifstream in("input.txt");
    std::ofstream out("output.txt");
    if (!in || !out) {
        std::cerr << "Could not open input.txt / output.txt\n";
        return 1;
    }

    int instances = 0;
    in >> instances;
    for (int i = 0; i < instances; ++i) {
        int width = 0, height = 0, lines = 0;
        in >> width >> height >> lines;

        char buffer[64];
        std::snprintf(buffer, sizeof buffer, "%.10f", solve(width, height, lines));
        out << buffer << '\n';
    }
    return 0;
}
