# Randomized Tetris – Dynamic Programming (CS 590, Project 2)

This repository holds the code and the written answers for questions **6** and **7** of the project report
(the part assigned to Sakshi Deshpande), plus the coding portion (Section 4 of the handout).
Questions 1–5 are written by teammates; the short "How the DP works" section below only states the
formulation the code uses, so the answers can be checked against each other.

## The problem in one paragraph

A board has `w` columns and `h` rows. Single blocks drop, one at a time, into a uniformly random column
and stack (no lines are ever removed). The game is **won** as soon as `ℓ` complete rows exist (every column
holds at least `ℓ` blocks) and **lost** as soon as some column reaches height `h`. Given `w`, `h`, `ℓ`, the
program outputs the probability of winning.

## Build and run

```
g++ -o tetris *.cpp
./tetris          # reads input.txt, writes output.txt
```

`input.txt`: first line `p`, then `p` lines `w h ℓ`.
`output.txt`: `p` lines, each the win probability as a decimal (10 digits after the point, e.g. `0.6250000000`).

Example: `input.txt` = `3 / 2 4 2 / 2 4 1 / 2 10 1` gives `0.625`, `0.875`, `0.998046875`
(the last two match the handout's formula `1 − 0.5^(h−1)`).

## Files

| File | Purpose |
|---|---|
| `main.cpp` | Reads `input.txt`, picks a method, writes `output.txt` |
| `config_dp.h/.cpp` | Iterative DP over sorted board configurations (the method in the report) |
| `column_dp.h/.cpp` | Polynomial-time DP used only when there are too many configurations (see "Large boards") |
| `tests/` | Brute-force checker, cross-check program, Monte Carlo simulation, sample inputs |

## How the DP works (formulation used by the code)

* **State**: a board configuration, stored as the *sorted* list of column heights (handout hint 2: boards
  that are permutations of each other have identical probabilities, so only one representative is kept).
* **Value** `P(c)`: the probability that the game reaches configuration `c`.
* **Transition**: a block lands in a column of height `v` with probability `1/w`. If `m` columns currently have
  height `v`, the move "grow one column of height `v`" has probability `m/w` and produces one sorted configuration.
* **Terminal states**: a configuration whose smallest column is `≥ ℓ` is a **win**; one whose tallest column
  is `≥ h` (reached before a win) is a **loss** and is dropped.
* **Answer**: the sum of `P(c)` over all winning configurations (this is the "only look at winning
  configurations" idea in the handout's diagram: 0.375 + 0.125 + 0.125 = 0.625 for 4×2, ℓ = 2).

## Report question 6 – a valid iteration order

Every move adds exactly **one** block, so a configuration holding `k` blocks can only be reached from
configurations holding `k − 1` blocks. Therefore a valid order is:

> Process configurations in **increasing order of their total number of blocks** (the sum of the column
> heights). First the empty board (0 blocks), then every reachable configuration with 1 block, then every one
> with 2 blocks, and so on. Within the group of configurations that have the same number of blocks, any order works.

Why it is valid: when a configuration `c` with `k` blocks is processed, every configuration that can lead to
`c` has `k − 1` blocks and has already been processed, so `P(c)` is final before it is used to compute the
probabilities of the `(k+1)`-block configurations. Non-terminal configurations have all heights `≤ h − 1`, so
there are at most `w(h − 1) + 1` groups.

(Equivalently, in terms of the base-(h+1) encoding of the handout, any order in which a configuration is handled
after all configurations with a smaller digit sum.)

## Report question 7 – pseudocode for the iterative algorithm

```
TETRIS-WIN-PROBABILITY(w, h, ℓ)
    if ℓ ≤ 0 then return 1                      // nothing to complete
    if ℓ > h then return 0                      // a full row can never be built in time

    win ← 0
    current ← empty table;  current[(0, 0, …, 0)] ← 1       // sorted heights, probability of reaching

    for k ← 0 to w·(h − 1) do                    // k = number of blocks on the board
        next ← empty table
        for each configuration c = (c1 ≤ c2 ≤ … ≤ cw) in current do
            for each maximal run of equal heights in c do
                let j be the LAST index of the run, m the run length
                q ← current[c] · m / w            // probability of dropping into a column of this height
                c' ← c with cj increased by 1     // still sorted
                if c'1 ≥ ℓ then                   // smallest column ≥ ℓ: ℓ full rows
                    win ← win + q
                else if c'w ≥ h then              // tallest column reached the top first
                    skip                          // loss: contributes nothing
                else
                    next[c'] ← next[c'] + q
        current ← next
    return win
```

Cost: at most `C(w + h − 1, w)` configurations, each handled in `O(w)` time (compare with the unsorted
`(h + 1)^w` configurations). This is what `config_dp.cpp` implements.

## Large boards

The handout allows up to 100 × 100, where `C(w + h − 1, w)` is astronomically large (about 10^58 for 100 × 100),
so no configuration-based method can finish. When the number of sorted configurations exceeds 2·10^6, `main.cpp`
therefore switches to `column_dp.cpp`, an exact polynomial-time DP that I added on top of the report's method:

* The game is won exactly when, at the moment the first column reaches height `h`, every column already holds `≥ ℓ` blocks.
* Conditioning on which column reaches `h` first and when, the other columns have heights in `[ℓ, h − 1]`, and
  `P(win) = w · Σ_m w^−(h+m) · (h−1+m)! / (h−1)! · g[m]`, where `g[m]` is the coefficient of `x^m` in
  `(Σ_{a=ℓ}^{h−1} x^a / a!)^(w−1)`. `g` is built one column at a time (a knapsack-style DP), in `O(w² · h²)` time overall.
* To avoid floating-point underflow, `g` is computed with the weights rescaled by `s^a` and unscaled in log space.

Note: the handout requires a dynamic-programming solution and says "purely combinatorial solutions will not
receive significant credit". The column method uses closed-form multinomial counts plus a DP, so it is more
combinatorial than the configuration DP. The report's pseudocode (Q4/Q7) describes the configuration DP; the
column method is only a fallback so that big inputs still finish. It can be deleted without affecting the report
(remove `column_dp.*` and the fallback branch in `main.cpp`).

## Assumptions (please check against the handout / TA if in doubt)

1. `ℓ = 0` → probability 1 (the game is already won). `ℓ > h` → probability 0.
2. If the same block both completes the `ℓ`-th row and reaches the top (only possible when `w = 1` and `ℓ = h`),
   the win is counted first. The handout does not say which takes precedence; this affects only that corner case.
3. Output has 10 digits after the decimal point; change the format string in `main.cpp` if more digits are needed.

## Testing

* `tests/brute_force.py` — independent exact solver (Python `Fraction`, unsorted boards, plain recursion).
  The program's output equals it on all 165 cases in `tests/input_small.txt` (`w ≤ 5`, `h ≤ 6`, every `ℓ` from 0 to `h + 1`).
* `tests/compare.cpp` — cross-checks configuration DP against the column DP on 441 small cases (0 mismatches) and the
  two agree to 1.6·10^-14 on 117 wider cases up to 16 columns / 30 rows.
* Handout examples: 4×2, ℓ = 2 → 0.625; `w = 2, ℓ = 1` → `1 − 0.5^(h−1)`.
* `tests/monte_carlo.cpp` — simulation (200,000 games per instance), used as a sanity check on boards too large for the brute force. It agrees with the DP on 100×100 (ℓ = 50: 0.9097 vs 0.9095), 50×10 (ℓ = 1: 0.4935 vs 0.4938), 30×20 (ℓ = 10: 0.0084 vs 0.0084) and 60×30 (ℓ = 12: 0.1759 vs 0.1760).
* Speed: all 100 × 100 instances finish in well under a second.

Run the checks:

```
python3 tests/brute_force.py < tests/input_small.txt > expected.txt
cp tests/input_small.txt input.txt && ./tetris && diff output.txt expected.txt
g++ -O2 -o compare tests/compare.cpp config_dp.cpp column_dp.cpp && ./compare
```
