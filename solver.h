#ifndef SOLVER_H
#define SOLVER_H

#define UNREVEALED 9
#define BOMB       10
#define SAFE       11
#define UNSURE     12

typedef struct minegrid {
    int** grid;
    int rows;
    int columns;
} MineGrid;

MineGrid *newGrid(int rows, int columns);
void deleteGrid(MineGrid* grid);

void solve(int** grid, int rows, int columns);

// -1: error, 0: not solved, 1: solved, 2: not solved but changed
int simple_solve_grid(int** grid, int rows, int columns);
int simple_solve_cell(int** grid, int rows, int columns, int r, int c);

typedef struct searchnode {
    struct searchnode *up;
    struct searchnode *down;
    struct searchnode *left;
    struct searchnode *right;

    struct searchnode *prev;

    int r;
    int c;
} SearchNode;

SearchNode *newNode(int r, int c, SearchNode* currentNode);

// fill all spaces with specified value stopping at any value 1-8(inclusive)
void floodSpace(int** grid, int rows, int columns, int r, int c, int value);

#endif
