// column_dp.h
// Polynomial-time dynamic program used when the number of sorted board
// configurations is too large to enumerate (see README, "Large boards").
#ifndef COLUMN_DP_H
#define COLUMN_DP_H

// Same quantity as winProbabilityConfigDP, computed column by column.
double winProbabilityColumnDP(int width, int height, int lines);

#endif
