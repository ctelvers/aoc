#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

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

int main()
{
	int nlines;
	char** puzzle = read_file("day03_input.txt", &nlines);
	int len = strlen(puzzle[0]);
	int xs = 0;
	int ys = 0;
	int xr = 0;
	int yr = 0;
	int* houses = malloc(sizeof(int) * (len + 1));
	int nhouses = 1;
	houses[0] = (xs & 0xffff) | (ys & 0xffff) << 16;

	for(int i = 0; i < len; i++) {
	    int house_number;
		if ((i & 1) == 0) {
			//santa's go
			if(puzzle[0][i] == '^') {
				ys++;
			}
			if(puzzle[0][i] == '>') {
				xs++;
			}
			if(puzzle[0][i] == '<') {
				xs--;
			}
			if(puzzle[0][i] == 'v') {
				ys--;
			}
			house_number = (xs & 0xffff) | (ys & 0xffff) << 16;
		} else {
			//robot's go
			if(puzzle[0][i] == '^') {
				yr++;
			}
			if(puzzle[0][i] == '>') {
				xr++;
			}
			if(puzzle[0][i] == '<') {
				xr--;
			}
			if(puzzle[0][i] == 'v') {
				yr--;
			}
			house_number = (xr & 0xffff) | (yr & 0xffff) << 16;
		}
		bool save = true;
		for(int h = 0; h < nhouses; h++) {
			if(houses[h] == house_number) {
				save = false;
				break;
			}
		}
		if (save) {
			houses[nhouses] = house_number;
			nhouses++;
		}
		printf("%i %c s = (%i,%i) r = (%i,%i)\n", i & 1, puzzle[0][i], xs, ys, xr, yr);
	}
	printf("number of houses = %i\n",nhouses);
	// 	for (int i = 0; i < nhouses; i++) {
	// 		printf("%i,%i\n", houses[i] & 0xffff, houses[i] >> 16);
	// 	}

	return 0;
}
