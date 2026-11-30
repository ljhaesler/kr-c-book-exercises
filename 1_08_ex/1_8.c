/*
 * exercise 1-8
 * write a program to count
 * blanks, tabs, and newlines
*/

#include <stdio.h>

int main() {
	// the program can be run with `./a.out < test.txt`
	int c, nl, blank, tab;

	nl = blank = tab = 0;
	while ((c = getchar()) != EOF)
		if (c == '\n') ++nl;
		else if (c == '\t') ++tab;
		else if (c == ' ') ++blank;
	
	printf("Newlines\tBlanks\tTabs\n");
	printf("%d\t\t%d\t%d\n", nl, blank, tab);
}
