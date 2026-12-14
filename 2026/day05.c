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
		if (buffer[i] == ' ') {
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
		if (buffer[i] == ' ') {
			buffer[i] = 0;
			if (i+ 1 < n) lines [j++] = & buffer[i + 1];
		}
	}
	return lines;
}

int calculator(char* btn, int v) {
	int n1, n2;
	if (strcmp(btn, "[nop]") == 0) {
		return v;
	} else if (strcmp(btn, "[bksp]") == 0) {
		return v / 10;
	} else if (strcmp(btn, "[oct]") == 0) {
		char tmp[10];
		sprintf(tmp, "%o", v);
		return atoi(tmp);
	} else if (sscanf(btn, "[%i->%i]", &n1, &n2) == 2) {
		char tmp[10];
		sprintf(tmp, "%i", v);
		for (int i = 0; i < strlen(tmp); i++) {
			if (tmp[i] == '0' + n1) {
				tmp[i] = '0' + n2;
			}
		}
		return atoi(tmp);
	} else if (sscanf(btn, "[%i]", &n1) == 1) {
		return v * 10 + n1;
	} else if (sscanf(btn, "[*%i]", &n1) == 1) {
		return v * n1;
	} else if (sscanf(btn, "[/%i]", &n1) == 1) {
		return v / n1;
	}
	return 0;
}

void node(char** buttons, int nbuttons, int v, int d, int* nums, int* nnums) {
	if (d < 3) {
		for (int i = 0; i < nbuttons; i++) {
			int r = calculator(buttons[i], v);
			printf("%s %i, ", buttons[i], r);

			bool missing = true;
			for (int i = 0; i < *nnums; i++) {
				if (nums[i] == r)
					missing = false;
			}
			if (missing) {
				nums[*nnums] = r;
				(*nnums)++;
			}


			node(buttons, nbuttons, r, d + 1, nums, nnums);
		}
		printf("\n");
	}
}

void node2(char** buttons, int nbuttons, int v, int* nums, int* nnums) {
	bool missing = true;
	for (int i = 0; i < *nnums; i++) {
		if (nums[i] == v)
			missing = false;
	}
	if (missing) {
		nums[*nnums] = v;
		(*nnums)++;
		for (int i = 0; i < nbuttons; i++) {
			int r = calculator(buttons[i], v);
			if (r < 10000) {
				node2(buttons, nbuttons, r, nums, nnums);
			}
		}
		printf("\n");
	}

}


int main()
{
	printf("0 [8] = %i\n", calculator("[8]", 0));
	printf("1 [8] = %i\n", calculator("[8]", 1));
	printf("1 [7] = %i\n", calculator("[7]", 1));
	printf("3 [*7] = %i\n", calculator("[*7]", 3));
	printf("42 [/7] = %i\n", calculator("[/7]", 42));
	printf("123 [2->7] = %i\n", calculator("[2->7]", 123));
	printf("12 [oct] = %i\n", calculator("[oct]", 12));
	printf("12345 [bksp] = %i\n", calculator("[bksp]", 12345));

	int nbuttons;
	char** buttons = read_file("day05_input.txt", &nbuttons);

	for (int i = 0; i < nbuttons; i++) {
		printf("%s\n", buttons[i]);
	}

	int nnums = 0;
	int nums[10000];

	/*
		for (int b1 = 0; b1 < nbuttons; b1++)
			for (int b2 = 0; b2 < nbuttons; b2++)
				for (int b3 = 0; b3 < nbuttons; b3++) {
					int n = calculator(buttons[b1], 0);
					n = calculator(buttons[b2], n);
					n = calculator(buttons[b3], n);
					printf("%s %s %s = %i\n", buttons[b1], buttons[b2], buttons[b3], n);
					bool missing = true;
					for (int i = 0; i < nnums; i++) {
						if (nums[i] == n)
							missing = false;
					}
					if (missing) {
						nums[nnums] = n;
						nnums++;
					}
				}
		int part1 = 0;
		for (int i = 0; i < nnums; i++) {
			part1 += nums[i];
		}

		printf("part1 = %i\n", part1);

		bool tenthousand[10000];
	*/

	node(buttons, nbuttons, 0, 0, nums, &nnums);

	int part1 = 0;
	for (int i = 0; i < nnums; i++) {
		part1 += nums[i];
	}

	printf("part1 = %i\n", part1);

	nnums = 0;
	node2(buttons, nbuttons, 0, nums, &nnums);

	int part2 = 0;
	for (int i = 0; i < nnums; i++) {
		part2 += nums[i];
	}

	printf("part2 = %i\n", part2);

	return 0;
}
