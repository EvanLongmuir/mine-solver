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

    // if(r > 0 && c > 0               && grid[r-1][c-1] == UNREVEALED) unrevealed_neighbours++;
    // if(r > 0                        && grid[r-1][c]   == UNREVEALED) unrevealed_neighbours++;
    // if(r > 0 && c < columns-1       && grid[r-1][c+1] == UNREVEALED) unrevealed_neighbours++;

    // if(c > 0                        && grid[r][c-1]   == UNREVEALED) unrevealed_neighbours++;
    // if(c < columns-1                && grid[r][c+1]   == UNREVEALED) unrevealed_neighbours++;

    // if(r < rows-1 && c > 0          && grid[r+1][c-1] == UNREVEALED) unrevealed_neighbours++;
    // if(r < rows-1                   && grid[r+1][c]   == UNREVEALED) unrevealed_neighbours++;
    // if(r < rows-1 && c < columns-1  && grid[r+1][c+1] == UNREVEALED) unrevealed_neighbours++;


    if(c > 0){
        if(grid[r][c-1] == UNREVEALED || grid[r][c-1] == UNSURE) unrevealed_neighbours++;
        if(grid[r][c-1] == BOMB) bomb_neighbours++;
    }
    if(c < columns-1){
        if(grid[r][c+1] == UNREVEALED || grid[r][c+1] == UNSURE) unrevealed_neighbours++;
        if(grid[r][c+1] == BOMB) bomb_neighbours++;
    }
    if(r > 0){
        if(grid[r-1][c] == UNREVEALED || grid[r-1][c] == UNSURE) unrevealed_neighbours++;
        if(grid[r-1][c] == BOMB) bomb_neighbours++;
        if(c > 0){
            if(grid[r-1][c-1] == UNREVEALED || grid[r-1][c-1] == UNSURE) unrevealed_neighbours++;
            if(grid[r-1][c-1] == BOMB) bomb_neighbours++;
        }
        if(c < columns-1){
            if(grid[r-1][c+1] == UNREVEALED || grid[r-1][c+1] == UNSURE) unrevealed_neighbours++;
            if(grid[r-1][c+1] == BOMB) bomb_neighbours++;
        }
    }
    if(r < rows-1){
        if(grid[r+1][c] == UNREVEALED || grid[r+1][c] == UNSURE) unrevealed_neighbours++;
        if(c > 0){
            if(grid[r+1][c-1] == UNREVEALED || grid[r+1][c-1] == UNSURE) unrevealed_neighbours++;
            if(grid[r+1][c-1] == BOMB) bomb_neighbours++;
        }
        if(c < columns-1){
            if(grid[r+1][c+1] == UNREVEALED || grid[r+1][c+1] == UNSURE) unrevealed_neighbours++;
            if(grid[r+1][c+1] == BOMB) bomb_neighbours++;
        }
    }


    if(grid[r][c] - bomb_neighbours == unrevealed_neighbours){
        if(c > 0){
            if(grid[r][c-1] == UNREVEALED || grid[r][c-1] == UNSURE) grid[r][c-1] = BOMB;
        }
        if(c < columns-1){
            if(grid[r][c+1] == UNREVEALED || grid[r][c+1] == UNSURE) grid[r][c+1] = BOMB;
        }
        if(r > 0){
            if(grid[r-1][c] == UNREVEALED || grid[r-1][c] == UNSURE) grid[r-1][c] = BOMB;
            if(c > 0){
                if(grid[r-1][c-1] == UNREVEALED || grid[r-1][c-1] == UNSURE) grid[r-1][c-1] = BOMB;
            }
            if(c < columns-1){
                if(grid[r-1][c+1] == UNREVEALED || grid[r-1][c+1] == UNSURE) grid[r-1][c+1] = BOMB;
            }
        }
        if(r < rows-1){
            if(grid[r+1][c] == UNREVEALED || grid[r+1][c] == UNSURE) grid[r+1][c] = BOMB;
            if(c > 0){
                if(grid[r+1][c-1] == UNREVEALED || grid[r+1][c-1] == UNSURE) grid[r+1][c-1] = BOMB;
            }
            if(c < columns-1){
                if(grid[r+1][c+1] == UNREVEALED || grid[r+1][c+1] == UNSURE) grid[r+1][c+1] = BOMB;
            }
        }
    }
    else if(grid[r][c] - bomb_neighbours == 0){ 
        if(c > 0){
            if(grid[r][c-1] == UNREVEALED || grid[r][c-1] == UNSURE) grid[r][c-1] = SAFE;
        }
        if(c < columns-1){
            if(grid[r][c+1] == UNREVEALED || grid[r][c+1] == UNSURE) grid[r][c+1] = SAFE;
        }
        if(r > 0){
            if(grid[r-1][c] == UNREVEALED || grid[r-1][c] == UNSURE) grid[r-1][c] = SAFE;
            if(c > 0){
                if(grid[r-1][c-1] == UNREVEALED || grid[r-1][c-1] == UNSURE) grid[r-1][c-1] = SAFE;
            }
            if(c < columns-1){
                if(grid[r-1][c+1] == UNREVEALED || grid[r-1][c+1] == UNSURE) grid[r-1][c+1] = SAFE;
            }
        }
        if(r < rows-1){
            if(grid[r+1][c] == UNREVEALED || grid[r+1][c] == UNSURE) grid[r+1][c] = SAFE;
            if(c > 0){
                if(grid[r+1][c-1] == UNREVEALED || grid[r+1][c-1] == UNSURE) grid[r+1][c-1] = SAFE;
            }
            if(c < columns-1){
                if(grid[r+1][c+1] == UNREVEALED || grid[r+1][c+1] == UNSURE) grid[r+1][c+1] = SAFE;
            }
        }
    }
    else{
        if(c > 0){
            if(grid[r][c-1] == UNREVEALED || grid[r][c-1] == UNSURE) grid[r][c-1] = UNSURE;
        }
        if(c < columns-1){
            if(grid[r][c+1] == UNREVEALED || grid[r][c+1] == UNSURE) grid[r][c+1] = UNSURE;
        }
        if(r > 0){
            if(grid[r-1][c] == UNREVEALED || grid[r-1][c] == UNSURE) grid[r-1][c] = UNSURE;
            if(c > 0){
                if(grid[r-1][c-1] == UNREVEALED || grid[r-1][c-1] == UNSURE) grid[r-1][c-1] = UNSURE;
            }
            if(c < columns-1){
                if(grid[r-1][c+1] == UNREVEALED || grid[r-1][c+1] == UNSURE) grid[r-1][c+1] = UNSURE;
            }
        }
        if(r < rows-1){
            if(grid[r+1][c] == UNREVEALED || grid[r+1][c] == UNSURE) grid[r+1][c] = UNSURE;
            if(c > 0){
                if(grid[r+1][c-1] == UNREVEALED || grid[r+1][c-1] == UNSURE) grid[r+1][c-1] = UNSURE;
            }
            if(c < columns-1){
                if(grid[r+1][c+1] == UNREVEALED || grid[r+1][c+1] == UNSURE) grid[r+1][c+1] = UNSURE;
            }
        }
    }

}
