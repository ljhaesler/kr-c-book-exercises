/*
 * exercise 1-10
 * write a program to copy its input to its output
 * replacing each tab by \t
 * each backspace by \b
 * each backslash by \\
*/

#include <stdio.h>

int main() {
	// program can be run with `./a.out < test.txt`
	int c;

	while ((c = getchar()) != EOF) {
		if (c == '\t') printf("\\t");
		else if (c == '\b') printf("\\b");
		// printing "\\" will only print one backslash
		// so we print "\\\\", which prints two
		else if (c == '\\') printf("\\\\");
		else printf("%c", c);
	}
}
