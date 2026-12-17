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

int* robot(char* maze, int size, int* nrobots) {
	*nrobots = 0;
	for(int i = 0; i < size; i++) {
		if(maze[i] == '@') {
			(*nrobots)++;
		}
	}
	printf("there are %i robots\n", *nrobots);
	int* r =  malloc((*nrobots) * sizeof(int));
	int c = 0;
	for(int i = 0; i < size; i++) {
		if(maze[i] == '@') {
			r[c] = i;
			c++;
		}
	}
	return r;
}

int shelter(char* maze, int size) {
	for(int i = 0; i < size; i++) {
		if(maze[i] == 'S') {
			return i;
		}
	}
	return 0;
}

int print(char* maze, int width, int height) {
	for(int h = 0; h < height; h++) {
		for(int w = 0; w < width; w++) {
			printf("%c", maze[h * width + w]);
		}
		printf("\n");
	}
}

int node(char* maze, int width, int height, int* pos, int npos, int step) {
	int* robots = malloc(sizeof(int));
	int nrobots = 0;
	int neighbours[4] = {-width, 1, width, -1 };
	// 	print(maze, width, height);
	for(int p = 0; p < npos; p++) {
		for(int n = 0; n < 4; n++) {
			int npos = pos[p] + neighbours[n];
			if(maze[npos] == '.') {
				// printf("found . at %i\n", n);
				maze[pos[p]] = '+';
				robots = realloc(robots, (nrobots + 1)*sizeof(int));
				robots[nrobots] = npos;
				nrobots++;
			} else if(maze[npos] == 'S') {
				// printf("found S at %i\n", npos);
				return step + 1;
			}
		}
	}
	free(pos);
	// 	for (int r = 0; r < nrobots; r++) {
	// 		printf("robot %i: %i\n", r, robots[r]);
	// 	}
	if (nrobots > 0)
		node(maze, width, height, robots, nrobots, step + 1);
}

int main()
{
	int height;
	char** puzzle = read_file("day10_input.txt", &height);
	int start = 0;
	long part1 = 1;
	for (int i = 0; i < height; i++) {
		if (strlen(puzzle[i]) == 0 || i + 1 == height) {
			int maze_height = i - start;
			if (i + 1 == height) maze_height++;
			int width = strlen(puzzle[i - 1]);
			char* maze = malloc(maze_height * width * sizeof(char));

			for(int h = 0; h < maze_height; h++) {
				for(int w = 0; w < width; w++) {
					printf("%c", puzzle[start + h][w]);
					maze[h * width + w] = puzzle[start + h][w];
				}
				printf("\n");
			}
			int shortest = 0;
			int nrobots;
			int* robots = robot(maze, width * maze_height, &nrobots);
			for (int r = 0; r < nrobots; r++) {
				int* one_robot = malloc(sizeof(int));
				one_robot[0] = robots[r];

				shortest += node(maze, width, maze_height, one_robot, 1, 0);
			}
			printf("shortest = %i\n", shortest);
			part1 *= shortest;
			start = i + 1;
		}
	}
	printf("part 1 = %li\n", part1);
	return 0;
}
