#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SIZE 2600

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

void save(int** t, int row, int val) {
	for(int col = 0; col < 4; col++) {
		if(t[row][col] == 0) {
			t[row][col] = val;
			// printf("row %i col %i = val %i\n", row, col, val);
			return;
		}
	}
	return;
}

int len(int* row) {
	int count = 0;
	for (int i = 0; i < 4; i++)
		if (row[i] > 0)
			count++;
	return count;
}

void print(int** table) {
	printf("table\n--------------------------------\n");
	for (int i = 1; i < SIZE; i++) {
		if (len(table[i]) > 0) {
			printf("% 5i | ", i);
			for(int j = 0; j < 4; j++) {
				if (table[i][j] > 0)
					printf("% 5i ", table[i][j]);
				else
					printf("      ");
			}
			printf(" | %i\n", len(table[i]));
		}
	}
	printf("summary\n--------------------------------\n");
	int lengths[5];
	for (int i = 0; i < 5; i++)
		lengths[i] = 0;

	for (int i = 0; i < SIZE; i++) {
		int l = len(table[i]);
		lengths[l]++;
	}
	for (int i = 1; i < 5; i++)
		printf("%i with %i connections\n", lengths[i], i);
	printf("--------------------------------\n");
}

void destroy(int** table, int n) {
	for (int i = 1; i < SIZE; i++) {
		for(int j = 0; j < 4; j++) {
			if (table[i][j] == n) {
				//printf("remove %i from row %i\n", n, i);
				table[i][j] = 0;
			}
		}
	}
}

int count_rows_of_length_l(int** table, int l) {
	int count = 0;
	for (int i = 1; i < SIZE; i++)
		if (len(table[i]) == l)
			count++;
	return count;
}

int main()
{
	int length;
	char** puzzle = read_file("day06_input.txt", &length);

	int** table = malloc(SIZE * sizeof(int*));
	for (int i = 0; i < SIZE; i++) {
		table[i] = malloc(4 * sizeof(int));
		for(int j = 0; j < 4; j++) {
			table[i][j] = 0;
		}
	}

	for(int l = 0; l < length; l++) {
		int n1, n2, n3, n4, n5;
		int r = sscanf(puzzle[l], "%i-%i,%i,%i,%i", &n1, &n2, &n3, &n4, &n5);
		if (r > 1) {
			save(table, n1, n2);
			save(table, n2, n1);
		}
		if (r > 2) {
			save(table, n1, n3);
			save(table, n3, n1);
		}
		if (r > 3) {
			save(table, n1, n4);
			save(table, n4, n1);
		}
		if (r > 4) {
			save(table, n1, n5);
			save(table, n5, n1);
		}
	}

	print(table);

	int count = count_rows_of_length_l(table, 4);
	printf("count_rows_of_length_l = %i\n", count);

	while(count > 1) {
	    int to_remove[SIZE];
	    int n = 0;
		for (int i = 1; i < SIZE; i++) {
			if (len(table[i]) <= 3) {
			    to_remove[n] = i;
			    n++;
			}
		}
		for (int i = 0; i < n; i++) {
		    int rm = to_remove[i];
			for(int k = 0; k < 4; k++) {
				table[rm][k] = 0;
			}
			destroy(table, rm);
		}
		print(table);
		count = count_rows_of_length_l(table, 4);
		printf("count_rows_of_length_l = %i\n", count);
	}

    int part1 = 0;
	for (int i = 1; i < SIZE; i++) {
		if (len(table[i]) == 4) {
		    part1 = i;
		}
	}

    printf("part 1 = %i\n", part1);

	return 0;
}
