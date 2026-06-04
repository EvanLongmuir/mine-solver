#ifndef SOLVER_H
#define SOLVER_H

#define UNREVEALED 9
#define BOMB       10
#define SAFE       11
#define UNSURE     12

void solve(int** grid, int rows, int columns);
void simple_solve_cell(int** grid, int rows, int columns, int r, int c);

#endif
