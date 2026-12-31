#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

uint32_t rotateLeft(uint32_t x, uint32_t n) {
	return (x << n) | (x >> (32 - n));
}

// https://en.wikipedia.org/wiki/MD5
void md5(unsigned char* message, size_t len, unsigned char* digest) {
	uint32_t s[64] = { 7, 12, 17, 22,7, 12, 17, 22,7, 12, 17, 22,7, 12, 17, 22,
	                   5,9, 14, 20,5,9, 14, 20,5,9, 14, 20,5,9, 14, 20,
	                   4, 11, 16, 23,4, 11, 16, 23,4, 11, 16, 23,4, 11, 16, 23,
	                   6, 10, 15, 21,6, 10, 15, 21,6, 10, 15, 21,6, 10, 15, 21
	                 };

	uint32_t K[64] = { 0xd76aa478, 0xe8c7b756, 0x242070db, 0xc1bdceee,
	                   0xf57c0faf, 0x4787c62a, 0xa8304613, 0xfd469501,
	                   0x698098d8, 0x8b44f7af, 0xffff5bb1, 0x895cd7be,
	                   0x6b901122, 0xfd987193, 0xa679438e, 0x49b40821,
	                   0xf61e2562, 0xc040b340, 0x265e5a51, 0xe9b6c7aa,
	                   0xd62f105d, 0x02441453, 0xd8a1e681, 0xe7d3fbc8,
	                   0x21e1cde6, 0xc33707d6, 0xf4d50d87, 0x455a14ed,
	                   0xa9e3e905, 0xfcefa3f8, 0x676f02d9, 0x8d2a4c8a,
	                   0xfffa3942, 0x8771f681, 0x6d9d6122, 0xfde5380c,
	                   0xa4beea44, 0x4bdecfa9, 0xf6bb4b60, 0xbebfbc70,
	                   0x289b7ec6, 0xeaa127fa, 0xd4ef3085, 0x04881d05,
	                   0xd9d4d039, 0xe6db99e5, 0x1fa27cf8, 0xc4ac5665,
	                   0xf4292244, 0x432aff97, 0xab9423a7, 0xfc93a039,
	                   0x655b59c3, 0x8f0ccc92, 0xffeff47d, 0x85845dd1,
	                   0x6fa87e4f, 0xfe2ce6e0, 0xa3014314, 0x4e0811a1,
	                   0xf7537e82, 0xbd3af235, 0x2ad7d2bb, 0xeb86d391
	                 };

	uint32_t a0 = 0x67452301;
	uint32_t b0 = 0xefcdab89;
	uint32_t c0 = 0x98badcfe;
	uint32_t d0 = 0x10325476;

	size_t padded = ((len + 8) / 64 + 1) * 64;
	unsigned char* m = malloc(padded * sizeof(char));
	memcpy(m, message, len);

	m[len] = 0x80;
	for(size_t i = len + 1; i < padded; i++)
		m[i] = 0x0;

	uint64_t len_bits = (uint64_t)len * 8;
	for (size_t i = 0; i < 8; i++)
		m[padded - 8 + i] = (len_bits >> (8 * i)) & 0xff;

	for (size_t x = 0; x < padded; x += 64) {
		uint32_t* M = (uint32_t*)(&m[x]);
		uint32_t A = a0;
		uint32_t B = b0;
		uint32_t C = c0;
		uint32_t D = d0;
		for (int i = 0; i < 64; i++) {
			uint32_t F, g;
			if (0 <= i && i <= 15) {
				F = (B & C) | ((~B) & D);
				g = i;
			}
			else if (16 <= i && i <= 31) {
				F = (D & B) | ((~D) & C);
				g = (5*i + 1) % 16;
			}
			else if (32 <= i && i <= 47) {
				F = B ^ C ^ D;
				g = (3*i + 5) % 16;
			}
			else if (48 <= i && i <= 63) {
				F = C ^ (B | (~D));
				g = (7*i) % 16;
			}
			F = F + A + K[i] + M[g];
			A = D;
			D = C;
			C = B;
			B = B + rotateLeft(F, s[i]);
		}
		a0 += A;
		b0 += B;
		c0 += C;
		d0 += D;
	}
	free(m);

	uint32_t out[4] = { a0, b0, c0, d0 };
	for (size_t i = 0; i < 16; i++)
		digest[i] = (out[i / 4] >> (8 * (i % 4))) & 0xff;
}

int main()
{
	char s[32];
	unsigned char digest[16];
	for(int j = 1; ; j++) {
		sprintf(s, "ckczppom%d", j);
		md5(s, strlen(s), digest);
        // to get the part 2 use the first if statemnt and pert one is commented out and use that insted for part1.
		if (digest[0] == 0 && digest[1] == 0 && digest[2] == 0) {
		// part 1 answer : if (digest[0] == 0 && digest[1] == 0 && digest[2] < 16) {
			printf("%s: ", s);
			for(int i = 0; i < 16; i++) {
				printf("%02x", digest[i] & 0xff);
			}
			printf("\n");
			printf("found it!! %i\n", j);
			break;
		}
	}
	return 0;
}
