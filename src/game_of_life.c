#include <ncurses.h>
#include <stdio.h>

#define FIELD_WIDTH 80
#define FIELD_HEIGHT 25
#define MIN_DELAY 50
#define MAX_DELAY 1000
#define DELAY_STEP 50
#define INITIAL_DELAY 200

static int neighbors(int field[FIELD_HEIGHT][FIELD_WIDTH], int row, int col);
static void load_field(int field[FIELD_HEIGHT][FIELD_WIDTH]);
static void calc_next(int field[FIELD_HEIGHT][FIELD_WIDTH], int buffer[FIELD_HEIGHT][FIELD_WIDTH]);
static void copy_state(int dest[FIELD_HEIGHT][FIELD_WIDTH], int src[FIELD_HEIGHT][FIELD_WIDTH]);
static void draw_field(int field[FIELD_HEIGHT][FIELD_WIDTH], int delay_ms);
static void init_display(void);
static int process_key(int ch, int* delay_ms);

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

static void calc_next(int field[FIELD_HEIGHT][FIELD_WIDTH], int buffer[FIELD_HEIGHT][FIELD_WIDTH]) {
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
}

static void copy_state(int dest[FIELD_HEIGHT][FIELD_WIDTH], int src[FIELD_HEIGHT][FIELD_WIDTH]) {
    for (int row = 0; row < FIELD_HEIGHT; row++) {
        for (int col = 0; col < FIELD_WIDTH; col++) {
            dest[row][col] = src[row][col];
        }
    }
}

static void draw_field(int field[FIELD_HEIGHT][FIELD_WIDTH], int delay_ms) {
    for (int row = 0; row < FIELD_HEIGHT; row++) {
        for (int col = 0; col < FIELD_WIDTH; col++) {
            mvaddch(row, col, field[row][col] ? '#' : '.');
        }
    }
    mvprintw(FIELD_HEIGHT, 0, "A/Z: speed  Space: quit  delay: %d ms", delay_ms);
    clrtoeol();
}

static void init_display(void) {
    initscr();
    cbreak();
    noecho();
    curs_set(0);
    keypad(stdscr, TRUE);
}

static int process_key(int ch, int* delay_ms) {
    int running = 1;
    if (ch == ' ') {
        running = 0;
    }
    if (ch == 'A' || ch == 'a') {
        if (*delay_ms > MIN_DELAY) {
            *delay_ms -= DELAY_STEP;
        }
    }
    if (ch == 'Z' || ch == 'z') {
        if (*delay_ms < MAX_DELAY) {
            *delay_ms += DELAY_STEP;
        }
    }
    return running;
}

int main(void) {
    int field[FIELD_HEIGHT][FIELD_WIDTH];
    int buffer[FIELD_HEIGHT][FIELD_WIDTH];
    int delay_ms = INITIAL_DELAY;
    int running = 1;

    load_field(field);
    init_display();

    while (running) {
        draw_field(field, delay_ms);
        refresh();
        timeout(delay_ms);
        int ch = getch();
        if (ch != ERR) {
            running = process_key(ch, &delay_ms);
        }
        calc_next(field, buffer);
        copy_state(field, buffer);
    }

    endwin();
    return 0;
}
