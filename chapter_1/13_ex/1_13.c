/*
 * exercise 1-13
 * write a program to print a histogram
 * of the lengths of words in its input
 * horizontally, or vertically
*/

#include <stdio.h>
#include <string.h>

#define M_WORD_LEN	33 // maximum word length (zero indexed, so 32)

int main(int argc, char *argv[]) {
	int horizontal = 0;

	if (argc > 2) {
		printf("usage: %s [--horizontal | --vertical]\n", argv[0]);
		return 1;
	}

	if (argc == 2) {
		if (strcmp(argv[1], "--horizontal") == 0) horizontal = 1;
		else if (strcmp(argv[1], "--vertical") == 0) horizontal = 0;

		else {
			printf("%s: unknown option '%s'\n", argv[0], argv[1]);
			printf("usage: %s [--horizontal | --vertical]\n", argv[0]);
			return 1;
		}
	}


	int c;
	int word_length = 0;
	int word_counts[M_WORD_LEN];
	
	for (int i = 0; i < M_WORD_LEN; ++i)
		word_counts[i] = 0;

	while (1) {
		c = getchar();

		if (c == ' ' || c == '\n' || c == '\t' || c == EOF) {
			if (word_length >= M_WORD_LEN) {
				++word_counts[32];
				word_length = 0;
			}

			else {
				++word_counts[word_length];
				word_length = 0;
			}

			if (c == EOF) break;
		}
		else ++word_length;
	}
	
	// draw horizontally
	if (horizontal == 1) {
		for (int i = 1; i < M_WORD_LEN; ++i) {
			printf("%2d%s ", i, i == M_WORD_LEN -1 ? "+:" : " :");
			for (int j = 0; j < word_counts[i]; ++j) printf("-");
			printf("\n");
		}
	} else {
	// draw vertically
		int most_counts = 0;
		for (int i = 1; i < M_WORD_LEN; ++i) {
			if (word_counts[i] > most_counts) most_counts = word_counts[i];
		}

		for (int i = most_counts; i > 0; --i) {
			for (int j = 1; j < M_WORD_LEN; ++j) {
				if (word_counts[j] >= i) printf("  *");
				else printf("   ");
			}
		printf("\n");
		}

		for (int i = 1; i < M_WORD_LEN; ++i) printf("%3d", i);
		printf("\n");
	}
}
