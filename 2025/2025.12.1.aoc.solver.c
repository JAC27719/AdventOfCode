#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <stdbool.h>


int main (int argc, char *argv[]) {
	const size_t MAX_LEN = 6;
	char buf[MAX_LEN];
	char *result;

	int num_rotations = 0;
	
	const size_t RANGE = 100;
	int lock[RANGE];
	for (int i = 0; i < RANGE; i++) {
		lock[i] = i;
	}

	int *cur = &lock[50];
	bool is_part_two = true; //TODO: Make this into one of the command line arguments
	while ((result = fgets(buf, MAX_LEN, stdin)) != NULL) {
		char direction = buf[0];
		//printf("buffer: %s\n", buf);
		printf("direction: %c\n", direction);

		char *ptr = (&buf[1]);
		int dist = atoi(ptr);
		
		printf("dist: %d\n", dist);
		
		int sign = direction == 'R' ? 1 : -1;
		for (int i = 0; i < dist; i++) {
			if (*cur == 0 && sign == -1) {
				cur = &lock[RANGE - 1];
				printf("cur: %d\n", *cur);
			} else if (*cur == RANGE - 1 && sign == 1) {
				cur = &lock[0];
				printf("cur: %d\n", *cur);
			} else {
				cur += sign;	
				printf("cur: %d\n", *cur);
			}
			
			if (*cur == 0 && (is_part_two || i == dist - 1)) {
				num_rotations++;
			}
		}

		//printf("current: %d\n", *cur);

	}
	printf("result: %d\n", *cur);
	printf("num rotations: %d", num_rotations);

	return 0;
}

