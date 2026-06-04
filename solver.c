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
