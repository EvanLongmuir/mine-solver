#ifndef SOLVER_H
#define SOLVER_H

#define UNREVEALED 9
#define BOMB       10
#define SAFE       11
#define UNSURE     12

void solve(int** grid, int rows, int columns);
void simple_solve_cell(int** grid, int rows, int columns, int r, int c);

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
