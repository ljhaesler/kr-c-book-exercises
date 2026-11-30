/*
 * exercise 1-9
 * write a program to copy its input to its output
 * replacing each string of one or more blanks
 * by a single blank
*/

#include <stdio.h>

int main() {
	// program can be run with `./a.out < test.txt`
	int c, blank;

	blank = 0;
	while((c = getchar()) != EOF) {
	// note that in C, ' ' and " " mean two
	// completely different things
		if (c == ' ') ++blank;
		else blank = 0;

		if (blank <= 1) printf("%c", c);
	}
}
