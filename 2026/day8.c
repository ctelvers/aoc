#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main()
{
// 	char* seed = "abcde";
// 	int start = 60 - 1;
// 	int length = 8;
	char* seed = "spwrnjck";
	int start = 1680 - 1;
	int length = 16;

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
    for(int i = 0; i < length; i++){
        part1[i] = s[start + i];
    }
    part1[length] = 0;
	printf("part 1 = %s\n", part1);

	return 0;
}
