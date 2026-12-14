#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

char** read_file(char* name, int* lc) {
	FILE* input = fopen(name,"r");
	fseek(input, 0L, SEEK_END);
	long length = ftell(input) + 1;
	fseek(input, 0L, SEEK_SET);
	char* buffer  = malloc(length);
	int n = fread(buffer, sizeof(char), length, input);
	fclose(input);
	buffer[n] = '\0';
	int line_count = 1;
	for (long i = 0; i < n; i++) {
		if (buffer[i]== '\n') {
			line_count++;
		}
	}
	*lc = line_count;
	char** lines = malloc(line_count * sizeof (*lines));
	int j = 0;
	lines[j] = buffer;
	j++;
	for (int i = 0; i<n; i++) {
		if (buffer[i] == '\r') {
			buffer[i] = 0;
		}
		if (buffer[i] == '\n') {
			buffer[i] = 0;
			if (i+ 1 < n) lines [j++] = & buffer[i + 1];
		}
	}
	return lines;
}

long calc(long acc, char *input) {

	char c1, c2;
	long i1, i2;
	if (sscanf(input, "acc = acc %c %li if acc %c %li", &c1, &i1, &c2, &i2) == 4) {
		printf("acc = acc %c %li if acc %c %li\n", c1,i1,c2,i2);
		if(c2 == '<') {
			if(acc < i2) {
				if(c1 == '+') {
					return acc + i1;
				} else if(c1 == '-') {
					return acc - i1;
				}
			} else {
				return acc;
			}
		} else if(c2 == '>') {
			if(acc > i2) {
				if(c1 == '+') {
					return acc + i1;
				} else if(c1 == '-') {
					return acc - i1;
				}
			} else {
				return acc;
			}
		}
	} else if (sscanf(input, "acc = %li %c acc if acc %c %li", &i1, &c1, &c2, &i2) == 4) {
		printf("acc = %li %c acc if acc %c %li\n", i1,c1,c2,i2);
		if(c2 == '<') {
			if(acc < i2) {
				if(c1 == '+') {
					return i1 + acc;
				} else if(c1 == '-') {
					return i1 - acc;
				}
			} else {
				return acc;
			}
		} else if(c2 == '>') {
			if(acc > i2) {
				if(c1 == '+') {
					return i1 + acc;
				} else if(c1 == '-') {
					return i1 - acc;
				}
			} else {
				return acc;
			}
		}
	} else if (sscanf(input, "acc = acc %c %li", &c1, &i1) == 2) {
		printf("acc = acc %c %li\n", c1,i1);
		if(c1 == '+') {
			return acc + i1;
		} else if(c1 == '-') {
			return acc - i1;
		}
	} else if (sscanf(input, "acc = %li %c acc", &i1, &c1) == 2) {
		printf("acc = %li %c acc\n", i1,c1);
		if(c1 == '+') {
			return i1 + acc;
		} else if(c1 == '-') {
			return i1 - acc;
		}

	}

	return acc;
}

int main()
{
	int ndirections;
	char** directions = read_file("day11_input.txt", &ndirections);

	long part1 = 2026;
	for(int i = 0; i < ndirections; i++) {
		part1 = calc(part1, directions[i]);
		printf("acc = %i\n", part1);
	}


	printf("part1 = %li", part1);

	return 0;
}
