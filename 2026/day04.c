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

bool my_strcmp(char a[], char b[]) {
	int len_a = strlen(a);
	int len_b = strlen(b);
	for(int i = 0; i < len_a; i++) {
		if(a[i] != b[i % len_b] && a[i] != '?') {
			return false;
		}
	}
	return true;
}

void my_strncpy(char a[], char b[], int len) {
	int len_b = strlen(b);
	for(int i = 0; i < len; i++) {
		int j = i;
		while (j < len_b && b[j] == '?') {
			j += len;
		}
		if (j < len_b) {
			a[i] = b[j];
		} else {
			a[i] = '?';
		}
	}
}

int process(char *p) {
	for(int l = 1; l < strlen(p); l++) {
		char* copy = malloc(l * sizeof(char) + 1);
		my_strncpy(copy, p, l);
		copy[l] = 0;
		//printf(": %s\n", copy);
		if(my_strcmp(p, copy)) {
			//printf("YAYAY %i\n", l);
			free(copy);
			return l;
		}
		free(copy);
	}
	return strlen(p);
}

int main()
{
	int height;
	char** puzzle = read_file("day04_input.txt", &height);

	int part1 = 0;
	for(int i  = 0; i < height; i++) {
		//printf("%s\n", puzzle[i]);
		part1 += process(puzzle[i]);
	}
	printf("part1 = %i\n", part1);
	
	int total_length = 0;
	for (int i  = 0; i < height; i++){
	    total_length += strlen(puzzle[i]);
	}
	char* comstr = malloc(total_length * sizeof(char) + 1);
	comstr[0] = 0;
	for (int i  = 0; i < height; i++){
	    strcat(comstr, puzzle[i]);
	}
	
	printf("part2 = %i\n", process(comstr));
	
	return 0;
}
