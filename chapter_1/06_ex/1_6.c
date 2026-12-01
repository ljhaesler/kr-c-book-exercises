/*
 * exercise 1-6
 * verify that the expression
 * `getchar() != EOF`
 * is 0 or 1
*/

#include <stdio.h>

int main() {
	int c;
	
	// the program can be run with `./a.out < test.txt`
	// double parentheses are to silence compiler warnings
	while ((c = getchar() != EOF)) {
		printf("%d\n", c);
	}
	// if `c == 0`, then the while will exit immediately
	// so we printf here as well to show `c == 0`
	printf("%d\n", c);
}
