/*
 * exercise 1-17
 * write a program to print all input lines
 * that are longer than 80 characters
*/

#include <stdio.h>
#define MINLINE 80
#define MAXLINE 1000

/*
 * read a line from stdin
 * store inside char line[]
 * return the length of the line
*/
int read_line(char line[], int lim)
{
	int i, c;

	for (i = 0; i < lim - 1; ++i) {
		c = getchar();

		if (c == EOF || c == '\n') break;
		line[i] = c;
	}

	if (c == '\n') {
		line[i] = c;
		++i;
	}
	
	line[i] = '\0';
	return i;
}

int main()
{
	int len;
	char line[MAXLINE];

	while ((len = read_line(line, MAXLINE)) > 0)
		if (len > MINLINE) printf("%s", line);
}
