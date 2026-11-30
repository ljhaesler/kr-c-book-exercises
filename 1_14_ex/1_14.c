/*
 * exercise 1-14
 * write a program to print a histogram
 * of the frequencies of different characters
 * in its input
*/

#include <stdio.h>

#define CHARACTERS 128 // first 128 characters of ASCII

int main() {
	int c;
	int character_count[CHARACTERS];
	
	for (int i = 0; i < CHARACTERS; ++i)
		character_count[i] = 0;

	while (1) {
		c = getchar();

		if (c == EOF) break;
		else ++character_count[c];
	}
	
	// draw horizontally
	for (int i = 0; i < CHARACTERS; ++i) {
		if (character_count[i] == 0) continue;
		else if (i == '\n') printf("  \\n");
		else if (i == '\t') printf("  \\t");
		else if (i == ' ') printf("  SP");
		else if (i > ' ' && i < 127) printf("   %c", i);
		else printf("%4d", i);

		printf(": ");
		for (int j = 0; j < character_count[i]; ++j) printf("-");
		printf("\n");
	}
}
