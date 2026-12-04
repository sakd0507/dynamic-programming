// Cross-checks the two DP implementations against each other on a grid of inputs.
#include <cmath>
#include <cstdio>
#include "../column_dp.h"
#include "../config_dp.h"

int main() {
    int checked = 0, bad = 0;
    for (int w = 1; w <= 7; ++w)
        for (int h = 1; h <= 9; ++h)
            for (int l = 0; l <= h + 1; ++l) {
                double a = winProbabilityConfigDP(w, h, l);
                double b = winProbabilityColumnDP(w, h, l);
                ++checked;
                if (std::fabs(a - b) > 1e-12) {
                    ++bad;
                    std::printf("MISMATCH w=%d h=%d l=%d config=%.15f column=%.15f\n", w, h, l, a, b);
                }
            }
    std::printf("checked %d cases, %d mismatches\n", checked, bad);
    return bad != 0;
}
