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

char* waypoints = "roygbv";

int find(char c, int p) {
	int len = strlen(waypoints);
	for(int i = 0; i < len; i++) {
		if (waypoints[(p + i) % len] == c) {
			printf("found %c at %i\n", c, i + 1);
			return i + 1;
		}
	}
	return 0;
}

char* farwaypoints = "rvbgyo";

int find2(char c, int p) {
	int len = strlen(farwaypoints);
	for(int i = 0; i < len; i++) {
		if (farwaypoints[(p + i) % len] == c) {
			printf("found %c at %i\n", c, i);
			return i;
		}
	}
	return 0;
}

int* identify(char* p) {
	int len = strlen(p);
	int* counts = malloc(strlen(farwaypoints) * sizeof(int));
	for(int i = 0; i < strlen(farwaypoints); i++) {
		counts[i] = 0;
	}
	for(int i = 0; i < len; i++) {
	    int f = find2(p[i], 0);
		printf("char %c at %i. find(%c) = %i\n", p[i], i, p[i], f);
		counts[f]++;
	}
	for(int i = 0; i < strlen(farwaypoints); i++) {
		printf("counts[%i] = %i\n", i, counts[i]);
	}
	return counts;
}

int main()
{
	int nlines;
	char** puzzle = read_file("day02_input.txt", &nlines);
	int length = strlen(puzzle[0]);
	int robot = 0;
	for(int i = 0; i < length; i++) {
		printf("%c\n", puzzle[0][i]);
		robot += find(puzzle[0][i], robot + 1);
		printf("%i\n", robot);
	}
	printf("part 1 = %i\n", robot);

    int part2 = 0;
    int last = 0;
    int change = 0;
	int* counts = identify(puzzle[0]);
	for (int i = 0; i < strlen(farwaypoints); i++) {
        if (last == i - 1) {
            change++;
            printf(" change(%i) ", change);
        }
	    if (counts[i] > 0) {
	        printf(" +%i ", (6 - change));
    	    part2 += (6 - change);
    	    change = 0;
	    }
	    if (counts[i] > 1) {
	        printf(" +%i ", ((counts[i] - 1) * 6));
    	    part2 += ((counts[i] - 1) * 6);
	    }
	    last = i;
	}
	printf("\npart 2 = %i\n", part2);

	return 0;
}
