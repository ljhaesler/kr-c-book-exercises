/*
* exercise 1-12
* write a program that prints its input
* one word per line
*/

#include <stdio.h>

#define OUT   0 // OUTside of a word
#define IN    1 // INside of a word

int main() {
	int c, state, prev_state;

	state = OUT;
	while ((c = getchar()) != EOF) {
		prev_state = state;
		if (c == ' ' || c == '\n' || c == '\t')
			state = OUT;
		else
			state = IN;

		if (prev_state == IN && state == OUT)
			printf("\n");
		else if (state == IN)
			printf("%c", c);
	}
}
