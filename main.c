#include <ncurses.h>
#include <stdlib.h>
#include <string.h>
#include "solver.h"

#define COLOR_PAIR_1 1
#define COLOR_PAIR_2 2
#define COLOR_PAIR_3 3
#define COLOR_PAIR_4 4
#define COLOR_PAIR_5 5
#define COLOR_PAIR_6 6
#define COLOR_PAIR_7 7
#define COLOR_PAIR_8 8

#define COLOR_PAIR_CURSOR 9
#define COLOR_PAIR_BOMB   10
#define COLOR_PAIR_SAFE   11
#define COLOR_PAIR_UNSURE 12

static int rows, cols;
static int **grid;
static int cursor_row, cursor_col;


static void draw_grid(void) {
    int start_row = 2;

    for (int r = 0; r < rows; r++) {
        move(start_row + r, 0);
        for (int c = 0; c < cols; c++) {
            int cell = grid[r][c];
            int is_cursor = (r == cursor_row && c == cursor_col);

            if (is_cursor) attron(COLOR_PAIR(COLOR_PAIR_CURSOR));

            if (cell == BOMB) {
                attron(COLOR_PAIR(is_cursor ? COLOR_PAIR_CURSOR : COLOR_PAIR_BOMB));
                addch('B');
                attroff(COLOR_PAIR(is_cursor ? COLOR_PAIR_CURSOR : COLOR_PAIR_BOMB));
            } else if (cell == SAFE) {
                attron(COLOR_PAIR(is_cursor ? COLOR_PAIR_CURSOR : COLOR_PAIR_SAFE));
                addch('S');
                attroff(COLOR_PAIR(is_cursor ? COLOR_PAIR_CURSOR : COLOR_PAIR_SAFE));
            } else if (cell == UNSURE) {
                attron(COLOR_PAIR(is_cursor ? COLOR_PAIR_CURSOR : COLOR_PAIR_UNSURE));
                addch('U');
                attroff(COLOR_PAIR(is_cursor ? COLOR_PAIR_CURSOR : COLOR_PAIR_UNSURE));
            } else if (cell == UNREVEALED) {
                addch('X');
            } else if (cell == 0) {
                addch(ACS_BULLET);
            } else {
                attron(COLOR_PAIR(is_cursor ? COLOR_PAIR_CURSOR : cell));
                addch('0' + cell);
                attroff(COLOR_PAIR(is_cursor ? COLOR_PAIR_CURSOR : cell));
            }

            if (is_cursor) attroff(COLOR_PAIR(COLOR_PAIR_CURSOR));

            if (c < cols - 1) addch(' ');
        }
    }

    int status_row = start_row + rows + 1;
    move(status_row, 0);
    clrtoeol();
    mvprintw(status_row, 0, "cursor: (%d, %d)  |  h/j/k/l or arrows to move  |  q to quit",
             cursor_row, cursor_col);

    refresh();
}

static void draw_popup(const char *message) {
    int msg_len = (int)strlen(message);
    int win_w = msg_len + 4;
    int win_h = 5;
    int win_y = (LINES - win_h) / 2;
    int win_x = (COLS  - win_w) / 2;

    WINDOW *popup = newwin(win_h, win_w, win_y, win_x);
    box(popup, 0, 0);
    mvwprintw(popup, 2, 2, "%s", message);
    wrefresh(popup);

    getch();

    delwin(popup);
    clear();
    draw_grid();
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "usage: %s <rows> <cols>\n", argv[0]);
        return 1;
    }

    char *end;
    rows = (int)strtol(argv[1], &end, 10);
    if (*end != '\0' || rows <= 0) {
        fprintf(stderr, "error: rows must be a positive integer\n");
        return 1;
    }
    cols = (int)strtol(argv[2], &end, 10);
    if (*end != '\0' || cols <= 0) {
        fprintf(stderr, "error: cols must be a positive integer\n");
        return 1;
    }

    grid = malloc(rows * sizeof(int *));
    for (int r = 0; r < rows; r++) {
        grid[r] = malloc(cols * sizeof(int));
        for (int c = 0; c < cols; c++)
            grid[r][c] = UNREVEALED;
    }

    cursor_row = 0;
    cursor_col = 0;

    initscr();
    cbreak();
    noecho();
    keypad(stdscr, TRUE);
    curs_set(0);

    if (has_colors()) {
        start_color();
        init_pair(COLOR_PAIR_BOMB,   COLOR_BLACK, COLOR_RED);
        init_pair(COLOR_PAIR_SAFE,   COLOR_BLACK, COLOR_GREEN);
        init_pair(COLOR_PAIR_UNSURE, COLOR_BLACK, COLOR_YELLOW);
        init_pair(COLOR_PAIR_CURSOR, COLOR_BLACK, COLOR_WHITE);
        init_pair(COLOR_PAIR_1, COLOR_BLUE, COLOR_BLACK);
        init_pair(COLOR_PAIR_2, COLOR_GREEN, COLOR_BLACK);
        init_pair(COLOR_PAIR_3, COLOR_RED, COLOR_BLACK);
        init_pair(COLOR_PAIR_4, COLOR_MAGENTA, COLOR_BLACK);
        init_pair(COLOR_PAIR_5, COLOR_YELLOW, COLOR_BLACK);
        init_pair(COLOR_PAIR_6, COLOR_CYAN, COLOR_BLACK);
        init_pair(COLOR_PAIR_7, COLOR_CYAN, COLOR_BLACK);
        init_pair(COLOR_PAIR_8, COLOR_CYAN, COLOR_BLACK);
    }

    draw_grid();

    int ch;
    while ((ch = getch()) != 'q') {
        switch (ch) {
            case 'k': case KEY_UP:          if (cursor_row > 0)        cursor_row--;    break;
            case 'j': case KEY_DOWN:        if (cursor_row < rows - 1) cursor_row++;    break;
            case 'h': case KEY_LEFT:        if (cursor_col > 0)        cursor_col--;    break;
            case 'l': case KEY_RIGHT:       if (cursor_col < cols - 1) cursor_col++;    break;

            case '0': case ' ':             floodSpace(grid, rows, cols, cursor_row, cursor_col, 0); break;
            case '1':                       grid[cursor_row][cursor_col] = 1;           break;
            case '2':                       grid[cursor_row][cursor_col] = 2;           break;
            case '3':                       grid[cursor_row][cursor_col] = 3;           break;
            case '4':                       grid[cursor_row][cursor_col] = 4;           break;
            case '5':                       grid[cursor_row][cursor_col] = 5;           break;
            case '6':                       grid[cursor_row][cursor_col] = 6;           break;
            case '7':                       grid[cursor_row][cursor_col] = 7;           break;
            case '8':                       grid[cursor_row][cursor_col] = 8;           break;
            case 'x': case 'X': case 127:   floodSpace(grid, rows, cols, cursor_row, cursor_col, 9); break;
            case 'c': case 'C':             clearExtras(grid, rows, cols);              break;

            case '\n':                      if(solve(grid, rows, cols) == 1) draw_popup("invalid grid");
        }
        switch (ch) {
            case '1': case '2': case '3': case '4': case '5': case '6': case '7': case '8': 
                if(solve(grid, rows, cols) == 1) draw_popup("invalid grid");
        }
        draw_grid();
    }

    endwin();

    for (int r = 0; r < rows; r++)
        free(grid[r]);
    free(grid);

    return 0;
}
