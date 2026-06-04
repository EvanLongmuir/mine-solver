#include <ncurses.h>
#include <stdlib.h>
#include <string.h>

#define UNREVEALED 9
#define BOMB       10
#define SAFE       11

#define COLOR_PAIR_BOMB   1
#define COLOR_PAIR_SAFE   2
#define COLOR_PAIR_CURSOR 3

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
                addch('X');
                attroff(COLOR_PAIR(is_cursor ? COLOR_PAIR_CURSOR : COLOR_PAIR_BOMB));
            } else if (cell == SAFE) {
                attron(COLOR_PAIR(is_cursor ? COLOR_PAIR_CURSOR : COLOR_PAIR_SAFE));
                addch('X');
                attroff(COLOR_PAIR(is_cursor ? COLOR_PAIR_CURSOR : COLOR_PAIR_SAFE));
            } else if (cell == UNREVEALED) {
                addch('X');
            } else if (cell == 0) {
                addstr("\xc2\xb7"); /* U+00B7 middle dot, UTF-8 */
            } else {
                addch('0' + cell);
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
        init_pair(COLOR_PAIR_BOMB,   COLOR_WHITE, COLOR_RED);
        init_pair(COLOR_PAIR_SAFE,   COLOR_WHITE, COLOR_GREEN);
        init_pair(COLOR_PAIR_CURSOR, COLOR_BLACK, COLOR_WHITE);
    }

    draw_grid();

    int ch;
    while ((ch = getch()) != 'q') {
        switch (ch) {
            case 'k': case KEY_UP:    if (cursor_row > 0)        cursor_row--; break;
            case 'j': case KEY_DOWN:  if (cursor_row < rows - 1) cursor_row++; break;
            case 'h': case KEY_LEFT:  if (cursor_col > 0)        cursor_col--; break;
            case 'l': case KEY_RIGHT: if (cursor_col < cols - 1) cursor_col++; break;
        }
        draw_grid();
    }

    endwin();

    for (int r = 0; r < rows; r++)
        free(grid[r]);
    free(grid);

    return 0;
}
