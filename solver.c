#include <stdlib.h>
#include "solver.h"

void solve(int** grid, int rows, int columns){
    for(int i = 0; i < rows; i++){
        for(int j = 0; j < columns; j++){
            if(0 < grid[i][j] && grid[i][j] < 9) simple_solve_cell(grid, rows, columns, i, j);
        }
    }
     
}

void simple_solve_cell(int** grid, int rows, int columns, int r, int c){
    int num_bombs = grid[r][c];
    int unrevealed_neighbours = 0;
    int bomb_neighbours = 0;

    for(int i = -1; i <= 1 ; i++){
        if( r == 0 && i == -1)            continue;
        if( r == rows-1 && i == 1)        continue;
        for(int j = -1; j <= 1; j++){
            if( c == 0 && j == -1)        continue;
            if (c == columns-1 && j == 1) continue;
            if (i == 0 && j == 0)         continue;

            if(grid[r+i][c+j] == UNREVEALED || grid[r+i][c+j] == UNSURE) unrevealed_neighbours++;
            if(grid[r+i][c+j] == BOMB) bomb_neighbours++;
        }
    }

    for(int i = -1; i <= 1 ; i++){
        if( r == 0 && i == -1)            continue;
        if( r == rows-1 && i == 1)        continue;
        for(int j = -1; j <= 1; j++){
            if( c == 0 && j == -1)        continue;
            if (c == columns-1 && j == 1) continue;
            if (i == 0 && j == 0)         continue;

            if(grid[r+i][c+j] == UNREVEALED || grid[r+i][c+j] == UNSURE){
                if(num_bombs - bomb_neighbours == unrevealed_neighbours) grid[r+i][c+j] = BOMB;
                else if(num_bombs - bomb_neighbours == 0) grid[r+i][c+j] = SAFE;
                else grid[r+i][c+j] = UNSURE;
            }
        }
    }

}

SearchNode *newNode(int r, int c, SearchNode* currentNode){
    SearchNode *node = malloc(sizeof(SearchNode));
    node->r = r;
    node->c = c;
    node->prev = currentNode;

    node->up    = NULL;
    node->down  = NULL;
    node->left  = NULL;
    node->right = NULL;

    return node;
}

void floodSpace(int** grid, int rows, int columns, int r, int c, int value){
    SearchNode *current = newNode(r, c, NULL);
    for(int i = 0; i<10000000; i++){
        grid[current->r][current->c] = value;
        if(r > 0 && grid[current->r-1][current->c] != value && !(0 < grid[current->r-1][current->c] && grid[current->r-1][current->c] < 9)){
            r = r-1;
            current->up = newNode(r, c, current);
            current = current->up;
        }
        else if(r < rows-1 && grid[current->r+1][current->c] != value && !(0 < grid[current->r+1][current->c] && grid[current->r+1][current->c] < 9)){
            r = r+1;
            current->down = newNode(r, c, current);
            current = current->down;
        }
        else if(c > 0 && grid[current->r][current->c-1] != value && !(0 < grid[current->r][current->c-1] && grid[current->r][current->c-1] < 9)){
            c = c-1;
            current->left = newNode(r, c, current);
            current = current->left;
        }
        else if(c < columns-1 && grid[current->r][current->c+1] != value && !(0 < grid[current->r][current->c+1] && grid[current->r][current->c+1] < 9)){
            c = c+1;
            current->right = newNode(r, c, current);
            current = current->right;
        }
        else{
            if(current->prev == NULL) return;

            SearchNode* next = current->prev;
            free(current);
            current = next;
            r = current->r;
            c = current->c;
        }
    }
    exit(1);
}
