#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <stdbool.h>
#include <string.h>

typedef struct {
	long long start;
	long long end;
} Range;

int comp_ranges(const void *a, const void *b) {
	Range ar = *(Range *)a;
	Range br = *(Range *)b;
	
	if (ar.start < br.start) {
		return false;
	} else if (ar.start == br.start && ar.end < br.end) {
		return false;
	}
	return true;
}

void print_range(const Range range) {
	printf("{ start: %lld, end: %lld } \n", range.start, range.end);
}

int main (int argc, char *argv[]) {
	bool is_part_two = true;

	const size_t MAX_LEN = 100;
	char buf[MAX_LEN];

	long long sum = 0;

	size_t ranges_capacity = 16;
	size_t ranges_size = 0;
	Range *ranges = (Range *) malloc(sizeof(Range) * ranges_capacity);

	size_t items_capacity = 16;
	size_t items_size = 0;
	long long *items = (long long *) malloc(sizeof(long long) * ranges_capacity);


	bool ranges_processed = false;

	char *result;
	while ((result = fgets(buf, MAX_LEN, stdin)) != NULL) {
		//printf("buf: %s\n", buf);
		fflush(stdout);

		if (strlen(buf) == 1) {
			ranges_processed = true;
			continue;
		}

		if (!ranges_processed) {
			char *start_ptr = &buf[0];
			char *end_ptr = &buf[0];
			Range range;
			while (*start_ptr != '\0') {
				if (*end_ptr == '-') {
					range.start = strtoll(start_ptr, NULL, 10);		
					start_ptr = end_ptr + 1;
				}
				if (*end_ptr == ',' || *end_ptr == '\n') {
					range.end = strtoll(start_ptr, NULL, 10);
					//print_range(range);

					if (ranges_size == ranges_capacity) {
						ranges_capacity *= 2;
						ranges = (Range *) realloc(ranges, sizeof(Range) * ranges_capacity);
					} 

					ranges[ranges_size] = range;
					ranges_size++;

					start_ptr = end_ptr + 1;
				}
				end_ptr += 1;
			}
		} else {
			long long item = strtoll(buf, NULL, 10);

			if (items_size == items_capacity) {
				items_capacity *= 2;
				items = (long long *) realloc(items, sizeof(long long) * items_capacity);
			} 

			items[items_size] = item;
			items_size++;

		}
	}

	if (!is_part_two) {
		for (int j = 0; j < items_size; j++) {
			for (int i = 0; i < ranges_size; i++) {
				print_range(ranges[i]);
				//printf("Item: %lld\n", items[j]);

				if (items[j] >= ranges[i].start && items[j] <= ranges[i].end) {
					sum += 1;
					break; // Don't want to double count items for overlapping ranges
				}
					
			}
		}
	}
	free(items);

	if (is_part_two) {
		// Sort ranges
		qsort(ranges, ranges_size, sizeof(Range), comp_ranges);	

		size_t merged_ranges_capacity = 16;
		size_t merged_ranges_size = 0;
		Range *merged_ranges = (Range *) malloc(sizeof(Range) * merged_ranges_capacity);

		for (int i = 0; i < ranges_size; i++) {
			bool merged = false;


			for (int j = 0; j < merged_ranges_size; j++) {
				if ((ranges[i].start <= merged_ranges[j].end && ranges[i].start >= merged_ranges[j].start) || (ranges[i].end >= merged_ranges[j].start && ranges[i].end <= merged_ranges[j].end)) {
					merged_ranges[j].end = ranges[i].end > merged_ranges[j].end ? ranges[i].end : merged_ranges[j].end;

					merged_ranges[j].start = ranges[i].start < merged_ranges[j].start ? ranges[i].start : merged_ranges[j].start;
					merged = true;
					break;

				} 
			}

			if (!merged) {
				if (merged_ranges_size == merged_ranges_capacity) {
					merged_ranges_capacity *= 2;
					merged_ranges = (Range *) realloc(merged_ranges, sizeof(Range) * merged_ranges_capacity);
				} 

				merged_ranges[merged_ranges_size] = ranges[i];
				merged_ranges_size++;
			}
		}

		qsort(merged_ranges, merged_ranges_size, sizeof(Range), comp_ranges);	

		for (int i = 0; i < merged_ranges_size; i++) {
			printf("Merged range: "); 
			print_range(merged_ranges[i]);
			sum += (merged_ranges[i].end + 1) - merged_ranges[i].start;
		}
		printf("merged ranges: %zu\n", merged_ranges_size);				

		free(merged_ranges);
	}

	free(ranges);

	printf("sum: %lld\n", sum);
	return 0;
}

