#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <stdbool.h>
#include <string.h>


int main (int argc, char *argv[]) {
	const size_t MAX_LEN = 102;
	char buf[MAX_LEN];

	bool is_part_two = false;
	// Read in the entire file
	char *result;
	long long sum = 0;
	while ((result = fgets(buf, MAX_LEN, stdin)) != NULL) {
		printf("buf: %s\n", buf);

		char *ptr = &buf[0];

		// Clear newline characters
		for (int i = 0; i < strlen(buf); i++) {
			if (!isdigit(buf[i])) {
				buf[i] = '\0';
			}
		}

		char num[13] = {'\0','\0','\0','\0','\0','\0','\0','\0','\0','\0','\0','\0','\0'};
		int index = 0;
		int total_selected = 0;
		while (total_selected < 12) {
			char max = '0';
			for (int i = index; i < strlen(buf) - (11 - total_selected); i++) {
				bool is_new_max = buf[i] > max ? true : false;
				
				if (is_new_max) {
					max = buf[i];
					index = i + 1;	
				}
			}
			num[total_selected] = max;	
			total_selected++;
		}

		printf("Highest Voltage: %s\n", num);
		sum += strtoll(num, NULL, 10);

	}

	printf("sum: %lld\n", sum);
	return 0;
}

