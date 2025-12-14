#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <stdbool.h>
#include <string.h>

typedef struct {
	int x;
	int y;
} Move;

bool is_valid_move(int r, int c, int rows, int cols, Move move) {
	if (r + move.x >= cols || r + move.x < 0
	|| c + move.y >= rows || c + move.y < 0) {
		return false;
	}

	return true;
}

int main (int argc, char *argv[]) {
	const size_t MAX_WIDTH = 142;
	const size_t HEIGHT = 140;
	char buf[MAX_WIDTH];
	char grid[MAX_WIDTH][HEIGHT];

	bool is_part_two = false;
	// Read in the entire file
	char *result;
	int sum = 0;
	int row = 0;
	while ((result = fgets(buf, MAX_WIDTH, stdin)) != NULL) {
		printf("buf: %s", buf);

		// Clear end of line chars
		for (int i = 0; i < strlen(buf); i++) {
			if (buf[i] == '\n') {
				buf[i] = '\0';
			}
		}

		for (int i = 0; i < strlen(buf); i++) {
			grid[row][i] = buf[i];
		}

		row++;
	}

	int rows = 140;	
	int cols = 140;
	Move moves[8] = { {1,1},{1,0},{0,1},{-1,-1},{-1,0},{0,-1},{1,-1},{-1,1} };

	int starting_sum = 0;
	do {
		starting_sum = sum;

		for (int r = 0; r < rows; r++) {
			for (int c = 0; c < cols; c++) {

				if (grid[r][c] == '@') {
					int occ_spots = 0;
					for (int i = 0; i < sizeof(moves) / sizeof(Move); i++) {
						if (is_valid_move(r,c,rows,cols,moves[i])
						&& grid[r + moves[i].x][c + moves[i].y] == '@') {
							occ_spots++;	
						}
					}

					if (occ_spots < 4) {
						sum += 1;
						grid[r][c] = 'x';
					}
				}
			}
		}
	} while (starting_sum != sum);

	printf("\n");
	for (int r = 0; r < rows; r++) {
		for (int c = 0; c < cols; c++) {
			printf("%c", grid[r][c]);
		}
		printf("\n");
	}

	printf("sum: %d\n", sum);
	return 0;
}

