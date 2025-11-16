#include <stdio.h>
#include <curses.h>
#include <wchar.h>

// board size
#define WIDTH 40
#define HEIGHT 40

// cell states
#define LIVE 1
#define DEAD 0

// boards
int board[HEIGHT][WIDTH];
int next[HEIGHT][WIDTH];

int check_neighbours(int y, int x)
{
	// only check for live neighbours
	int n = 0;

	// check up
	if (y > 0 && board[y - 1][x] == LIVE)
		n++;
	// check down
	if (y < HEIGHT - 1 && board[y + 1][x] == LIVE)
		n++;
	// check left
	if (x > 0 && board[y][x - 1] == LIVE)
		n++;
	// check right
	if (x < WIDTH - 1 && board[y][x + 1] == LIVE)
		n++;

	if (y > 0) {
		// check up-left
		if (x > 0 && board[y - 1][x - 1] == LIVE)
			n++;
		// check up-right
		if (x < WIDTH - 1 && board[y - 1][x + 1] == LIVE)
			n++;
	}

	if (y < HEIGHT - 1) {
		// check down-left
		if (x > 0 && board[y + 1][x - 1] == LIVE)
			n++;
		// check down-right
		if (x < WIDTH - 1 && board[y + 1][x + 1] == LIVE)
			n++;
	}

	return n;
}

void update_game(void)
{
	for (int y = 0; y < HEIGHT; y++) {
		for (int x = 0; x < WIDTH; x++) {
			if (board[y][x] == LIVE) {
				int n = check_neighbours(y, x);
				if (n == 2 || n == 3)
					next[y][x] = LIVE;
				else
					next[y][x] = DEAD;
			} else if (board[y][x] == DEAD &&
				   check_neighbours(y, x) == 3) {
				next[y][x] = LIVE;
			} else {
				next[y][x] = DEAD;
			}
		}
	}

	for (int y = 0; y < HEIGHT; y++)
		for (int x = 0; x < WIDTH; x++)
			board[y][x] = next[y][x];
}

void place_starter(void)
{
	// glider for testing purposes
	board[0][1] = board[1][2] = board[2][0] = board[2][1] = board[2][2] =
		LIVE;
}

void draw_board(void)
{
	for (int y = 0; y < HEIGHT; y++) {
		for (int x = 0; x < WIDTH; x++) {
			if (board[y][x] == LIVE)
				addch('O');
			else
				addch('.');

			if (x != WIDTH - 1)
				addch(' ');
		}
		addch('\n');
	}
}

void init_board(void)
{
	for (int y = 0; y < HEIGHT; y++)
		for (int x = 0; x < WIDTH; x++)
			board[y][x] = DEAD;
}

int main(void)
{
	init_board();
	place_starter();

	// curses init
	initscr();
	raw();
	curs_set(0);
	noecho();
	keypad(stdscr, TRUE);
	nodelay(stdscr, TRUE);

	for (;;) {
		clear();

		if (getch() != ERR)
			break;

		draw_board();
		update_game();

		refresh();
		napms(200);
	}

	// curses exit
	endwin();

	return 0;
}
