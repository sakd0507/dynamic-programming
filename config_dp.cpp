// config_dp.cpp
#include "config_dp.h"

#include <cmath>
#include <string>
#include <unordered_map>

namespace {

// A configuration is a string of `width` bytes, byte i = height of the i-th
// column, kept in non-decreasing order.  Using std::string gives us a cheap,
// hashable key.
using Config = std::string;
using Layer = std::unordered_map<Config, double>;

}  // namespace

double sortedConfigCount(int width, int height) {
    // C(width + height - 1, width) via log-gamma to avoid overflow.
    double logCount = std::lgamma(width + height) - std::lgamma(width + 1.0) -
                      std::lgamma(static_cast<double>(height));
    return std::exp(logCount);
}

double winProbabilityConfigDP(int width, int height, int lines) {
    if (lines <= 0) return 1.0;     // nothing to complete: already won
    if (lines > height) return 0.0; // a row can never be completed in time

    double winProbability = 0.0;

    // Layer k holds every non-terminal configuration with exactly k blocks.
    Layer current;
    current[Config(width, 0)] = 1.0;

    while (!current.empty()) {
        Layer next;
        for (const auto& entry : current) {
            const Config& cfg = entry.first;
            const double reach = entry.second;

            // Columns with equal height lead to the same sorted result, so
            // handle each run of equal heights once, weighted by its length.
            int runStart = 0;
            while (runStart < width) {
                int runEnd = runStart;
                while (runEnd + 1 < width && cfg[runEnd + 1] == cfg[runStart]) {
                    ++runEnd;
                }
                const int runLength = runEnd - runStart + 1;
                const double q = reach * runLength / width;

                // Growing the LAST column of the run keeps the vector sorted.
                Config nxt = cfg;
                ++nxt[runEnd];

                if (nxt[0] >= lines) {
                    winProbability += q;       // all columns hold >= lines blocks
                } else if (nxt[width - 1] >= height) {
                    // a column reached the top first: loss, discard
                } else {
                    next[nxt] += q;
                }
                runStart = runEnd + 1;
            }
        }
        current.swap(next);
    }
    return winProbability;
}
