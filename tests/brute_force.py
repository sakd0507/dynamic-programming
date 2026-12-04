"""Independent checker: exact probability via recursion over UNSORTED boards."""
from fractions import Fraction
from functools import lru_cache
import sys


def win_probability(w, h, l):
    if l <= 0:
        return Fraction(1)

    @lru_cache(maxsize=None)
    def p(heights):
        if min(heights) >= l:
            return Fraction(1)
        if max(heights) >= h:
            return Fraction(0)
        total = Fraction(0)
        for i in range(w):
            nxt = list(heights)
            nxt[i] += 1
            total += p(tuple(nxt))
        return total / w

    return p(tuple([0] * w))


if __name__ == "__main__":
    lines = sys.stdin.read().split()
    t = int(lines[0])
    for k in range(t):
        w, h, l = map(int, lines[1 + 3 * k: 4 + 3 * k])
        print("%.10f" % float(win_probability(w, h, l)))
