#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <stdbool.h>
#include <string.h>

typedef struct {
	long long start;
	long long end;
} Range;

void initialize_char_buffer(char *buffer, int len) {
	for (int i = 0; i < len; i++) {
		buffer[i] = '\0';	
	}	
}

long long get_repeat_val(long long val) {
	char str[11];
	initialize_char_buffer(str, 11);

	sprintf(str, "%lld", val);
	size_t len = strlen(str);

	if (len == 1) {
		return 0;
	}

	if (!(len % 2 == 0)) {
		if (len == 9) {
			char *first = &str[0];	
			char *second = &str[3];	
			char *third = &str[6];	

			bool is_repeat = true;
			for (int i = 0; i < 3; i++) {
				if (*first != *second || *first != *third) {
					is_repeat = false;
					return 0;
				}

				first += 1;
				second += 1;
				third += 1;
			}

			if (is_repeat) {
				printf("invalid: %s\n", str);
				return strtoll(str, NULL, 10);
			}
		}  

		char target = str[0];	

		for (int i = 1; i < len; i++) {
			if (str[i] != target) {
				return 0;
			}
		}
		
		printf("invalid: %s\n", str);
		return strtoll(str, NULL, 10);
	} else {
		char *first = &str[0];	
		char *second = &str[len / 2];	

		
		bool is_repeat = true;
		for (int i = 0; i < len / 2; i++) {
			if (*first != *second) {
				is_repeat = false;
				break;
			}

			first += 1;
			second += 1;
		}

		if (is_repeat) {
			printf("invalid: %s\n", str);
			return strtoll(str, NULL, 10);
		}

		if (len < 4) {
			return 0;
		}

		first = &str[0];	
		second = &str[2];	
		for (int i = 2; i < len; i++) {
			if (*first != *second) {
				return 0;
			}

			first += 1;
			second += 1;
		}

		printf("invalid: %s\n", str);
		return strtoll(str, NULL, 10);
	}

	printf("HIT HERE SOMEHOW! %s\n", str);
	return strtoll(str, NULL, 10);
}

void print_range(Range range) {
	printf("{ start: %lld, end: %lld } \n", range.start, range.end);
}

int main (int argc, char *argv[]) {
	const size_t MAX_LEN = 1000;
	char buf[MAX_LEN];

	const size_t RANGE_BUF_LEN = 11;
	char range_buf[RANGE_BUF_LEN];
	initialize_char_buffer(&range_buf[0], RANGE_BUF_LEN); // Initialize range buf with null terminators


		

	bool is_part_two = false;
	// Read in the entire file
	char *result;
	long long sum = 0;
	while ((result = fgets(buf, MAX_LEN, stdin)) != NULL) {
		printf("buf: %s\n", buf);

		char *start_ptr = &buf[0];
		char *end_ptr = &buf[0];
		Range range;
		while (*start_ptr != '\0') {
			if (*end_ptr == '-') {
				range.start = strtoll(start_ptr, NULL, 10);		
				//printf("range start: %lld\n", range.start);
				start_ptr = end_ptr + 1;
			}
			if (*end_ptr == ',' || *end_ptr == '\n') {
				range.end = strtoll(start_ptr, NULL, 10);
				//printf("range end: %lld\n", range.end);
				print_range(range);

				for (long long i = range.start; i <= range.end; i++) {
					sum += get_repeat_val(i);
				}
				start_ptr = end_ptr + 1;
			}
			end_ptr += 1;
		}
	}

	printf("sum: %lld\n", sum);
	return 0;
}

