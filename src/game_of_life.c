#include <ncurses.h>
#include <stdio.h>

#define FIELD_WIDTH 80
#define FIELD_HEIGHT 25

static int neighbors(int field[FIELD_HEIGHT][FIELD_WIDTH], int row, int col) {
    int count = 0;
    for (int dr = -1; dr <= 1; dr++) {
        for (int dc = -1; dc <= 1; dc++) {
            if (dr != 0 || dc != 0) {
                int r = (row + dr + FIELD_HEIGHT) % FIELD_HEIGHT;
                int c = (col + dc + FIELD_WIDTH) % FIELD_WIDTH;
                count += field[r][c];
            }
        }
    }
    return count;
}

static void load_field(int field[FIELD_HEIGHT][FIELD_WIDTH]) {
    char line[FIELD_WIDTH + 2];
    for (int row = 0; row < FIELD_HEIGHT; row++) {
        for (int col = 0; col < FIELD_WIDTH; col++) {
            field[row][col] = 0;
        }
        if (fgets(line, (int)sizeof(line), stdin) != NULL) {
            for (int col = 0; col < FIELD_WIDTH; col++) {
                field[row][col] = (line[col] == '1');
            }
        }
    }
    (void)freopen("/dev/tty", "r", stdin);
}

static void next_generation(int field[FIELD_HEIGHT][FIELD_WIDTH], int buffer[FIELD_HEIGHT][FIELD_WIDTH]) {
    for (int row = 0; row < FIELD_HEIGHT; row++) {
        for (int col = 0; col < FIELD_WIDTH; col++) {
            int n = neighbors(field, row, col);
            if (field[row][col] == 1) {
                buffer[row][col] = (n == 2 || n == 3);
            } else {
                buffer[row][col] = (n == 3);
            }
        }
    }
    for (int row = 0; row < FIELD_HEIGHT; row++) {
        for (int col = 0; col < FIELD_WIDTH; col++) {
            field[row][col] = buffer[row][col];
        }
    }
}

static void draw(int field[FIELD_HEIGHT][FIELD_WIDTH], int delay_ms) {
    for (int row = 0; row < FIELD_HEIGHT; row++) {
        for (int col = 0; col < FIELD_WIDTH; col++) {
            mvaddch(row, col, field[row][col] ? '#' : '.');
        }
    }
    mvprintw(FIELD_HEIGHT, 0, "A/Z: speed  Space: quit  delay: %d ms", delay_ms);
    clrtoeol();
}

int main(void) {
    int field[FIELD_HEIGHT][FIELD_WIDTH];
    int buffer[FIELD_HEIGHT][FIELD_WIDTH];
    int delay_ms = 200;
    int running = 1;

    load_field(field);

    initscr();
    cbreak();
    noecho();
    curs_set(0);
    keypad(stdscr, TRUE);

    while (running) {
        draw(field, delay_ms);
        refresh();
        timeout(delay_ms);

        int ch = getch();
        if (ch == ' ') {
            running = 0;
        }
        if (ch == 'A' || ch == 'a') {
            if (delay_ms > 50) {
                delay_ms -= 50;
            }
        }
        if (ch == 'Z' || ch == 'z') {
            if (delay_ms < 1000) {
                delay_ms += 50;
            }
        }

        next_generation(field, buffer);
    }

    endwin();
    return 0;
}
