#include <stdio.h>
#include <stdlib.h>
#include <string.h>



int main()
{
// 	char* seed = "abcde";
// 	long start = 60 - 1;
// 	long length = 8;
		char* seed = "spwrnjck";
		long start = 1680 - 1;
		long length = 16;

	char* s = strdup(seed);
	int n = 1;
	while (strlen(s) < start + length) {
		int l = strlen(s);
		char* s2 = malloc((l + n + 1) * sizeof(char));
		for (int i = 0; i < l + n; i++) {
			if (i < l) {
				s2[i] = s[i];
			} else {
				s2[i] = s[n + n - (i - l) - 2];
			}
		}
		s2[l + n] = 0;
		free(s);
		s = s2;
		n++;
	}
	char* part1 = malloc((length + 1) * sizeof (char));
	for(int i = 0; i < length; i++) {
		part1[i] = s[start + i];
	}
	part1[length] = 0;
	printf("part 1 = %s\n", part1);

	start += 100000000000000;

	for (long t = start; t < start + length; t++) {
		long len;
		long step;
		long v;
		int i = 0;
		long target = t;
		do {
			step = 0;
			do {
				step++;
				len = strlen(seed) + step * (step + 1) / 2;
		//		printf("step = %i, length %li\n", step, len);
			} while (len <= target);

			step--;
			len = strlen(seed) + step * (step + 1) / 2;
			v = step + step + len - target;
		//	printf("v = %li, step = %i, length %li\n", v, step, len);
			target = v;
			if (i++ == 10) exit(0);
		} while (v >= strlen(seed));

		printf("v = %li = %c\n", v, seed[v]);
	//	printf("step = %i, length %i\n", step, strlen(seed) + step * (step + 1) / 2);
	}

	return 0;
}
