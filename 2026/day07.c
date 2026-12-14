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

typedef struct coord {
    int x, y;
} coord;

coord* add(coord* p1, coord* p2) {
    coord* p3 = malloc(sizeof(coord));
    p3->x = p1->x + p2->x;
    p3->y = p1->y + p2->y;
    return p3;
}

coord* divide(coord* p1, int n) {
    coord* p3 = malloc(sizeof(coord));
    p3->x = p1->x / n;
    p3->y = p1->y / n;
    return p3;
}

coord* val(char *s) {
    coord* p = malloc(sizeof(coord));
    int vals[2];
    int r = 0;
    int sign = 1;
    vals[0] = 0;
    vals[1] = 0;
    for (int i = 0; i < strlen(s); i++) {
        if (s[i] == '+') {
        } else
        if (s[i] == '-') {
          sign = -1;
        } else
        if (isdigit(s[i])) {
            vals[r] = vals[r] * 10 + s[i] - '0';
        } else {
            vals[r] = sign * vals[r];
            r++;
            sign = 1;
        }
    }
    p->x = vals[0];
    p->y = vals[1] * sign;
    printf("        val returned (%i,%i)\n", p->x, p->y);
    return p;
}


coord* node(int nd, char** dir, char *var) {

	for(int i = 0; i < nd; i++) {
		// 		if (strncmp(dir[i], var, strlen(var)) == 0 && dir[i][strlen(var)] == ' ') {
		// 			printf("part1 = %s\n", dir[i]);
		char v1[20], v2[20], v3[20];
		if (sscanf(dir[i], "%s is between %s and %s", &v1, &v2, &v3) == 3) {
			if (strcmp(v1, var) == 0) {
			printf("between v1 = %s, v2 = %s, v3 = %s\n", v1,v2,v3);
				return divide(add(node(nd, dir, v2), node(nd, dir, v3)), 2);
			}
		} else if (sscanf(dir[i], "%s is at %s", &v1, &v2) == 2) {
			if (strcmp(v1, var) == 0) {
			printf("is at v1 = %s, v2 = %i\n", v1,val(v2));
				return val(v2);
			}
		} else if (sscanf(dir[i], "%s is %s from %s", &v1, &v2, &v3) == 3) {
			if (strcmp(v1, var) == 0) {
			printf("is from v1 = %s, v2 = %s, v3 = %s\n", v1,v2,v3);
				return add(node(nd, dir, v3), val(v2));
			}
		}
	}

	return 0;
}

int main()
{
	int ndirections;
	char** directions = read_file("day07_input.txt", &ndirections);
	
    coord* p1 = val("+123,-456");
    printf("%i, %i\n", p1->x, p1->y);
    coord* p2 = val("+123,-456");
    coord* p3 = divide(add(p1, p2), 2);
    printf("%i, %i\n", p3->x, p3->y);

	for(int i = 0; i < ndirections; i++) {
		printf("%s\n", directions[i]);
	}

	coord* part1 = node(ndirections, directions, "SHOVEL");
	printf("part1 = (%i,%i)", part1->x, part1->y);

	return 0;
}
