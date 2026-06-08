#include <stdlib.h>
#include "solver.h"

int solve(int** grid, int rows, int columns){
    clearExtras(grid, rows, columns);

    int result;
    do{ // simple solve until no more changes are made
        result = simple_solve_grid(grid, rows, columns);
    }while(result == 2);
    if(result == 1) return 0; // if solved
    if(result == -1){
        clearExtras(grid, rows, columns);
        return 1; // invalid grid
    }
 
    MineGrid *safeGrid = newGrid(rows, columns);
    for(int r = 0; r < rows; r++){
        for(int c = 0; c < columns; c++){
            if(grid[r][c] == SAFE || grid[r][c] == UNSURE) safeGrid->grid[r][c] = SAFE;
            else safeGrid->grid[r][c] = BOMB;
        }
    }
    MineGrid *testGrid = newGrid(rows, columns);
    for(int i = 1; i < 1000000; i++){
        int unsure = 0;
        int found = 0;
        for(int r = 0; r < rows; r++){
            for(int c = 0; c < columns; c++){
                testGrid->grid[r][c] = grid[r][c];
                if(testGrid->grid[r][c] == UNSURE){
                    unsure++;
                    if(i == unsure){
                        testGrid->grid[r][c] = BOMB;
                        found = 1;
                    }
                }
            }
        }
        if(found == 0) break;
        do{
            result = simple_solve_grid(testGrid->grid, rows, columns);
        } while(result == 2);
        if(result == -1) continue;

        for(int r = 0; r < rows; r++){
            for(int c = 0; c < columns; c++){
                if(safeGrid->grid[r][c] == SAFE && testGrid->grid[r][c] == BOMB)
                    safeGrid->grid[r][c] = BOMB;
            }
        }
    }
    for(int r = 0; r < rows; r++){
        for(int c = 0; c < columns; c++){
            if(safeGrid->grid[r][c] == SAFE)
                grid[r][c] = SAFE;
        }
    }
    deleteGrid(safeGrid);
    deleteGrid(testGrid);

    do{
        result = simple_solve_grid(grid, rows, columns);
    } while(result == 2);
    if(result == -1) {
        clearExtras(grid, rows, columns);
        return 1;
    }
    return 0;
}

int simple_solve_grid(int** grid, int rows, int columns){
    int solved = 1;
    int changed = 0;
    for(int i = 0; i < rows; i++){
        for(int j = 0; j < columns; j++){
            if(0 < grid[i][j] && grid[i][j] < 9){
                int result = simple_solve_cell(grid, rows, columns, i, j);
                if(result == -1) return -1;
                else if(result == 2) changed = 1;
                else if(result == 0) solved = 0;
            }
        }
    }
    if(solved)  return 1;
    if(changed) return 2;
    return 0;
}

int simple_solve_cell(int** grid, int rows, int columns, int r, int c){
    int num_bombs = grid[r][c];
    int unrevealed_neighbours = 0;
    int bomb_neighbours = 0;
    int changed = 0;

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

                if(grid[r+i][c+j] != UNSURE) changed = 1;
            }
        }
    }
    if(changed) return 2; // changed
    if(num_bombs - bomb_neighbours == unrevealed_neighbours || num_bombs - bomb_neighbours == 0) return 1; // solved
    if(num_bombs - bomb_neighbours >= unrevealed_neighbours) return -1; // unsolvable
    if(num_bombs - bomb_neighbours < 0) return -1; // unsolvable
    return 0; // not solved
}

void clearExtras(int** grid, int rows, int columns){
    for(int r = 0; r < rows; r++){
        for(int c = 0; c < columns; c++){
            if(!(0 <= grid[r][c] && grid[r][c] <= UNREVEALED)) grid[r][c] = UNREVEALED;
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
            SearchNode* next = current->prev;
            free(current);
            if(next == NULL) return;
            current = next;
            r = current->r;
            c = current->c;
        }
    }
    exit(1);
}

MineGrid *newGrid(int rows, int columns){
    int **igrid = malloc(rows * sizeof(int *));
    for(int r = 0; r < rows; r++){
        igrid[r] = malloc(columns * sizeof(int));
    }
    MineGrid *grid = malloc(sizeof(MineGrid));
    grid->grid = igrid;
    grid->columns = rows;
    grid->columns = columns;

    return grid;
}

void deleteGrid(MineGrid* grid){
    for(int r = 0; r < grid->rows; r++){
        free(grid->grid[r]);
    }
    free(grid->grid);
    free(grid);

    grid = NULL;
}
