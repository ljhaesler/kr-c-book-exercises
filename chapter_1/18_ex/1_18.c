/*
 * exercise 1-18
 * write a program to remove all trailing blanks
 * and tabs from each line of input
 * and delete entirely blank lines
*/

#include <stdio.h>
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

/*
 * removing trailing blanks and tabs is a bit
 * more challenging: I need to make sure all
 * characters until the end of the line are either
 * ' ' or '\t', and only then remove them.
 *
 * remove_trail will loop backwards over a line
 * until it hits a char that isn't ' ' or '\t'
 * => any ' ' or '\t' it encounters can be deleted
 * it requires a line, and the length of that line
*/
void remove_trail(char line[], int len)
{
	int i;

	for (i = len - 1; i >= 0; --i)
		if (line[i] != ' ' && line[i] != '\t' && line[i] != '\n')
			break;

	if (i == -1)
		line[0] = '\0';
	else {
		line[i+1] = '\n';
		line[i+2] = '\0';
	}
}

int main()
{
	int len;
	char line[MAXLINE];

	while ((len = read_line(line, MAXLINE)) > 0) {
		remove_trail(line, len);
		if (line[0] == '\0') continue;
		else printf("%s", line);
	}
}

