#include <stdio.h>
#include <stdlib.h>
#include <string.h>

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
	int part1 = 0;
	int height;
	char** puzzle = read_file("day03_input.txt", &height);
	int width = strlen(puzzle[0]);

	for (int y1 = 0; y1 < height; y1++) {
		for (int x1 = 0; x1 < width; x1++) {
			if (puzzle[y1][x1] == '#') {
				for (int x2 = x1 + 1; x2 < width; x2++) {
					if (y1 + x2 - x1 < height && puzzle[y1][x2] == '#' && puzzle[y1 + x2 - x1][x1] == '#' && puzzle[y1 + x2 - x1][x2] == '#') {
						part1 ++;
					}
				}
			}
		}
	}

	printf("part 1 = %i\n", part1);

	int part2 = 0;

	for (int y1 = 0; y1 < height; y1++) {
		for (int x1 = 0; x1 < width; x1++) {
			if (puzzle[y1][x1] == '#') {
				for (int y2 = y1; y2 < height; y2++) {
					for (int x2 = x1 + 1; x2 < width; x2++) {
						if (puzzle[y2][x2] == '#') {
							int dy = y2 - y1;
							int dx = x2 - x1;
							if (y2 + dx < height && x1 - dy >= 0 && puzzle[y1 + dx][x1 - dy] == '#' && puzzle[y2 + dx][x2 - dy] == '#') {
								part2 ++;
							}
						}
					}
				}
			}
		}
	}

	printf("part 2 = %i\n", part2);

	return 0;
}
