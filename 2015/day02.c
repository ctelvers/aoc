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

int main()
{
	int sizes;
	char** puzzle = read_file("day02_input.txt", &sizes);
	int l;
	int w;
	int h;
	int slack = 0;
	int part1 = 0;
	int part2 = 0;
	
	//area of the smallest side is the slack


	for(int i = 0; i < sizes; i++) {
		if(sscanf(puzzle[i], "%i x %i x %i", &l, &w, &h) == 3) {
			int op1 = l*w;
			int op2 = w*h;
			int op3 = h*l;
			int slack = op1;
			if(op2 <= slack) {
				slack = op2;
			}
			if(op3 <= slack) {
				slack = op3;
			}
			
		    int per1 = l+l+w+w;
			int per2 = w+w+h+h;
			int per3 = h+h+l+l;
			int ribbon = per1;
			if(per2 <= ribbon) {
				ribbon = per2;
			}
			if(per3 <= ribbon) {
				ribbon = per3;
			}
			int surface = 2*l*w + 2*w*h + 2*h*l;
			part1 = surface + slack + part1;
			printf("total surface area = %i\n", surface + slack);
			int bow = l*h*w;
			part2 = bow + ribbon + part2;
		}


	}
	printf("part1 = %i\n", part1);
	printf("part2 = %i\n", part2);
	return 0;
}
