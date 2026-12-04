// config_dp.h
// Iterative dynamic programming over *sorted* board configurations.
#ifndef CONFIG_DP_H
#define CONFIG_DP_H

// Probability of winning a game on a board with `width` columns and `height`
// rows when `lines` complete rows are needed to win.
//
// State  : the multiset of column heights, stored as a sorted vector.
// Value  : probability of reaching that state from the empty board.
// Order  : states are processed in layers of equal total block count
//          (see README, answer to question 6).
double winProbabilityConfigDP(int width, int height, int lines);

// Number of sorted configurations with heights in [0, height-1], i.e.
// C(width + height - 1, width).  Returned as a double (it can be huge);
// used to decide whether configuration DP is affordable.
double sortedConfigCount(int width, int height);

#endif
