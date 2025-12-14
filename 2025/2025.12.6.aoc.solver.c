#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <stdbool.h>
#include <string.h>
#include <math.h>
#include <limits.h>

typedef struct {
	int val;
	int offset;
} Parameter;

typedef struct {
	Parameter *parameters;
	size_t size;
	size_t capacity;
	char operand;
	int max_num_length;
	int global_offset;
} Equation;

Equation createEquation() {
	Equation eq = { .size = 0, .capacity = 16, .operand = ' ', .max_num_length = 0, .global_offset = INT_MAX };
	eq.parameters = (Parameter *)malloc(sizeof(Parameter) * eq.capacity);

	return eq;
}

void printParameters(Parameter *parameters, const size_t size) {
	printf(" parameters: { ");
	for (int i = 0; i < size; i++) {
		printf("val: %d, offset: %d", parameters[i].val, parameters[i].offset);
		if (i != size - 1) {
			printf(", ");
		}
	}
	printf(" }");
}

Parameter * addParameter(Parameter *parameters, size_t *size, size_t *capacity, int param, int offset) {
	if (*size == *capacity) {
		*capacity *= 2;
		parameters = (Parameter *) realloc(parameters, sizeof(Parameter) * (*capacity));
	}

	parameters[*size].val = param;
	parameters[*size].offset = offset;
	(*size)++;
	printf("Added ");
	printParameters(parameters, *size);
	printf("\n");
	return parameters;
	
}
void printEquation(Equation eq) {
	printf("Equation: { operand: %c, size: %zu, capacity: %zu, col size: %d, global offset: %d ", eq.operand, eq.size, eq.capacity, eq.max_num_length, eq.global_offset);
	printParameters(eq.parameters, eq.size);
	printf("}\n");
}
Equation * addEquation(Equation *equations, size_t *size, size_t *capacity, Equation eq) {
	if (*size == *capacity) {
		*capacity *= 2;
		equations = (Equation *) realloc(equations, sizeof(Equation) * (*capacity));
	}

	equations[*size] = eq;
	(*size)++;
	printf("Added ");
	printEquation(eq);
	return equations;
}

void freeEquations(Equation *equations, size_t size) {
	for (int i = 0; i < size; i++) {
		printEquation(equations[i]);
		free(equations[i].parameters);
	}
	free(equations);
}

long long calculateEquation(Equation eq, bool is_part_two) {
	long long result = 0;

	if (!is_part_two) {
		result = eq.parameters[0].val;
		for (int i = 1; i < eq.size; i++) {
			if (eq.operand == '*') {
				result *= eq.parameters[i].val;
			} else if (eq.operand == '+') {
				result += eq.parameters[i].val;
			}
		}
	} else {
		long long col_result = 0;
		int itr = 1;
		do {
			col_result = 0;
			for (int i = 0; i < eq.size; i++) {
				int local_offset = eq.parameters[i].offset - eq.global_offset;
				int num_digits = floor(log10(eq.parameters[i].val)) + 1;
				int delay = eq.max_num_length - (num_digits + local_offset);
				int multiplier = pow(10, eq.size - i - 1);
				int xths_place = pow(10, itr - 1 - delay);
				int col_num = 0;
				if (xths_place == 0
					|| (col_num = (eq.parameters[i].val / xths_place % 10)) == 0) {
					col_result /= 10;	
				}
				col_result += (col_num * multiplier);
			}

			if (itr == 1) {
				result += col_result;
			} else if (eq.operand == '*' && col_result != 0) {
				result *= col_result;
			} else if (eq.operand == '+') {
				result += col_result;
			}

			itr++;
		}
		while (col_result != 0);
	}
	
	return result;
}

bool isoperand(char param) {
	const size_t size = 2;
	char operands[size];
	operands[0] = '+';
	operands[1] = '*';
	
	for (int i = 0; i < size; i++) {
		if (param == operands[i]) {
			return true;
		}
	}
	return false;
}

/// <summary>Modifies incoming char pointer and moves it to the next non-whitespace character. Returns the number of whitespace characters encountered.</summary>
int clearWhiteSpace(char **ptr) {
	int num_whitespaces = 0;
	while (**ptr == ' ') {
		num_whitespaces++;
		*ptr += 1;
	}
	return num_whitespaces;
}

/// <summary>Increment pointer to next row and return true if there are more columns to parse</summary>
int moveToNextCol(char **ptr) {
	printf("Moving to next column: ");
	while (isdigit(**ptr) || isoperand(**ptr)) {
		printf("%c", **ptr);
		*ptr += 1;
	}
	
	printf("\n");
	int num_preceding_whitespaces = clearWhiteSpace(ptr);

	if (**ptr == '\0' || **ptr == '\n') {
		return 0;
	}

	return num_preceding_whitespaces;
}

int main (int argc, char *argv[]) {
	bool is_part_two = true; 

	const size_t MAX_LEN = 5000;
	char buf[MAX_LEN];

	long long sum = 0;

	size_t size = 0;
	size_t capacity = 16;
	Equation *equations = (Equation *)malloc(sizeof(Equation) * capacity);

	char *result;
	int row = 0;
	while ((result = fgets(buf, MAX_LEN, stdin)) != NULL) {
		int col = 0;
		char *ptr = &buf[0];
		int num_preceding_whitespaces = clearWhiteSpace(&ptr);
		int global_offset = 0;
		while (col == 0 || (num_preceding_whitespaces = moveToNextCol(&ptr)) != 0) {
			global_offset += num_preceding_whitespaces;
			if (row == 0) {
				Equation eq = createEquation();
				equations = addEquation(equations, &size, &capacity, eq);
			}
			if (!isoperand(*ptr)) {
				int param = atoi(ptr);
				equations[col].parameters = addParameter(equations[col].parameters, &equations[col].size, &equations[col].capacity, param, global_offset);
				int num_digits = floor(log10(param)) + 1;
				equations[col].max_num_length = num_digits > equations[col].max_num_length ? num_digits : equations[col].max_num_length;
				equations[col].global_offset = global_offset < equations[col].global_offset ? global_offset : equations[col].global_offset;
				global_offset += num_digits;
			} else {
				equations[col].operand = *ptr;
			}

			col++;
		}
		row++;
	}

	for (int i = 0; i < size; i++) {
		printf("Calculating equation...\n");
		printEquation(equations[i]);
		sum += calculateEquation(equations[i], is_part_two);
	}

	printf("Freeing...\n");
	freeEquations(equations, size);

	printf("sum: %lld\n", sum);
	return 0;
}

