# Randomized Tetris - Dynamic Programming (CS 590, Project 2)

## Build and run

    g++ -o tetris *.cpp
    ./tetris

The program reads `input.txt` (first line: number of instances p, then p lines `w h l`) and writes
`output.txt` (one win probability per line).

## Question 6: iteration order

Every block that drops adds exactly one block to the board. So a board with k blocks can only come
from a board with k-1 blocks. The order I recommend is to go through the boards by their total number
of blocks, which is the sum of the column heights. First the empty board, then all boards with 1 block,
then all boards with 2 blocks, and so on. The order inside one group does not matter. When we reach a
board, every board that leads to it has already been done, so its probability is final. A board that is
not won or lost has every column at most h-1 tall, so there are at most w(h-1)+1 groups.

## Question 7: iterative pseudocode

    TETRIS(w, h, l):
        if l <= 0: return 1                  // already won
        if l > h:  return 0                  // can never finish a row in time

        win = 0
        cur = { (0, 0, ..., 0) : 1 }         // sorted column heights -> probability of reaching it

        while cur is not empty:              // each pass = boards with one more block
            nxt = empty
            for each (c, p) in cur:
                for each distinct height v in c:
                    m  = number of columns of height v
                    c2 = c with the last column of height v made 1 taller (still sorted)
                    q  = p * m / w
                    if smallest column of c2 >= l:      win = win + q
                    else if tallest column of c2 >= h:  skip      // lost
                    else nxt[c2] = nxt[c2] + q
            cur = nxt

        return win

## Notes

- Boards that are column permutations of each other have the same probability, so only sorted boards are stored.
- For boards with too many sorted configurations (for example 100 x 100), `main.cpp` uses `column_dp.cpp`,
  a faster column-by-column method. Both methods give the same answers on the small cases I compared.
- Assumptions: l = 0 gives probability 1, and l > h gives probability 0.
