#include <stdio.h>
#include <stdlib.h>

#define SIZE 1000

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
		if (buffer[i] == '\n') {
			buffer[i] = 0;
			if (i+ 1 < n) lines [j++] = & buffer[i + 1];
		}
	}
	return lines;
}

int main()
{
	int size = 6;

	int fst = 0;
	int sec = 0;
	int trd = 0;

	int fst_b = 0;
	int sec_b = 0;
	int trd_b = 0;

	char** puzzle = read_file("day01_input.txt", &size);
	int bins[SIZE];

	for(int i = 0; i< SIZE; i++) {
		bins[i] = 0;
	}

	for(int i = 0; i<size; i++) {
		int n = atoi(puzzle[i]);
		printf("%i\n", n);
		bins[n]++;
	}

	for(int i = 0; i< SIZE; i++) {
		if(bins[i]) {
			printf("bins[%i] = %i\n", i, bins[i]);
			if(bins[i] >= fst) {
				trd = sec;
				sec = fst;
				fst = bins[i];

				trd_b = sec_b;
				sec_b = fst_b;
				fst_b = i;
			}
			else if (bins[i] >= sec) {
				trd = sec;
				sec = bins[i];

				trd_b = sec_b;
				sec_b = i;
			}
			else if (bins[i] >= trd) {
				trd = bins[i];

				trd_b = i;
			}
		}
	}
	printf("first = %i\nsecond = %i\nthird = %i\n", fst, sec, trd);
	printf("the answer is = %i\n", fst_b * sec_b * trd_b);

	int smallest[3];
	int smallest_b[3];
	for(int i = 0, j = 0; i < SIZE && j < 3; i++) {
		if (bins[i]) {
			smallest[j] = bins[i];
			smallest_b[j] = i;
			j++;
		}
	}
	for(int i = 0; i < 3; i++) {
		printf("smallest[%i] = %i\n", i, smallest[i]);
	}
	printf("\n");
	for(int i = 0; i< SIZE; i++) {
		if (bins[i]) {
			if (bins[i] < smallest[0]) {
				smallest[2] = smallest[1];
				smallest[1] = smallest[0];
				smallest[0] = bins[i];
				
				smallest_b[2] = smallest_b[1];
				smallest_b[1] = smallest_b[0];
				smallest_b[0] = i;
			}
			else if (bins[i] < smallest[1]) {
				smallest[2] = smallest[1];
				smallest[1] = bins[i];

				smallest_b[2] = smallest_b[1];
				smallest_b[1] = i;
			}
			else if (bins[i] < smallest[2]) {
				smallest[2] = bins[i];

				smallest_b[2] = i;
			}
		}
	}
	for(int i = 0; i < 3; i++) {
		printf("smallest[%i] = bin[%i] = %i\n", i, smallest_b[i], smallest[i]);
	}
	printf("the answer is = %i\n", smallest_b[0] * smallest_b[1] * smallest_b[2]);

	return 0;
}
