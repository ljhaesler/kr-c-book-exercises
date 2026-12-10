/*
 * exercise 2-2
 * write a loop equivalent to the for loop below
 * without using && or ||
*/

/*
 * for (i=0; i < lim-1 && (c=getchar()) != '\n' && c != EOF; ++i)
 *  	s[i] = c;
*/

#import <stdio.h>

int main()
{
	int i;
	int lim = 20;

	char c;
	char s[20];

	for (i = 0; i < lim-1; ++i) {
		c = getchar();

		if (c == '\n') break;
		if (c == EOF) break;

		s[i] = c;
	}
}
