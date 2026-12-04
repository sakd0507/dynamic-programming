// Monte Carlo estimate of the win probability (sanity check for large boards).
// Usage: ./mc < input-file   (same format as input.txt)
#include <cstdio>
#include <random>
#include <vector>

int main() {
    const int trials = 200000;
    std::mt19937_64 rng(12345);
    int p;
    std::scanf("%d", &p);
    while (p--) {
        int w, h, l;
        std::scanf("%d %d %d", &w, &h, &l);
        int wins = 0;
        for (int t = 0; t < trials; ++t) {
            std::vector<int> col(w, 0);
            int below = w;  // columns still lower than l
            while (true) {
                int c = rng() % w;
                ++col[c];
                if (col[c] == l && --below == 0) { ++wins; break; }
                if (col[c] >= h) break;
            }
        }
        std::printf("%.4f\n", static_cast<double>(wins) / trials);
    }
}
