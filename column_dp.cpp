// column_dp.cpp
//
// The game is won exactly when, at the moment the first column reaches the
// top (height h), every column already holds >= `lines` blocks.  Condition on
// the column j that reaches h first, at block number n.  The other w-1 columns
// then hold heights a_i in [lines, h-1] with sum n-h, and the number of block
// sequences is (n-1)! / ((h-1)! * prod a_i!).  Hence
//
//   P(win) = w * sum_m  w^-(h+m) * (h-1+m)!/(h-1)! * g[m],
//   g[m]   = [x^m] ( sum_{a=lines}^{h-1} x^a / a! )^(w-1)
//
// and g is built one column at a time with a knapsack-style DP.
//
// Numerical note: for wide boards g[m] underflows long double (it can be
// ~1e-8000).  We therefore build g'[m] = g[m] * s^m, i.e. every column weight
// x^a/a! becomes (s*x)^a/a!, and divide s^m back out in log space.
#include "column_dp.h"

#include <algorithm>
#include <cmath>
#include <vector>

double winProbabilityColumnDP(int width, int height, int lines) {
    if (lines <= 0) return 1.0;
    if (lines > height) return 0.0;

    // Rescaling factor s (see numerical note above) and weight[a] = s^a / a!.
    const long double scale = std::max(1.0L, height / 2.0L);
    std::vector<long double> weight(height, 1.0L);
    for (int a = 1; a < height; ++a) {
        weight[a] = weight[a - 1] * scale / a;
    }

    const int others = width - 1;
    const int maxSum = others * (height - 1);
    std::vector<long double> g(maxSum + 1, 0.0L);
    g[0] = 1.0L;

    int reachable = 0;  // largest index of g that can be non-zero so far
    for (int col = 0; col < others; ++col) {
        std::vector<long double> updated(maxSum + 1, 0.0L);
        for (int sum = 0; sum <= reachable; ++sum) {
            if (g[sum] == 0.0L) continue;
            for (int a = lines; a < height; ++a) {
                updated[sum + a] += g[sum] * weight[a];
            }
        }
        reachable += height - 1;
        g.swap(updated);
    }

    // Combine in log space: the factorials are far outside the range of double.
    const long double logW = std::log(static_cast<long double>(width));
    const long double logHm1Fact = std::lgamma(static_cast<long double>(height));  // ln (h-1)!
    const long double logScale = std::log(scale);
    long double total = 0.0L;
    for (int m = 0; m <= maxSum; ++m) {
        if (g[m] == 0.0L) continue;
        const int n = height + m;
        const long double logTerm = logW                                  // choice of column j
                                    - n * logW                            // w^-n
                                    + std::lgamma(static_cast<long double>(n))  // (n-1)!
                                    - logHm1Fact + std::log(g[m]) - m * logScale;
        total += std::exp(logTerm);
    }
    return static_cast<double>(total);
}
