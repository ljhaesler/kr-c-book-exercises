/*
 * exercise 1-19
 * write a function `reverse(s) that reverses
 * the character string `s`.
 * then write a program that reverses its input
 * one line at a time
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
 * takes an input string, and the length of that string
 * it will reverse the input string in place
 * like in the other exercises, I'm not implementing any
 * handling for strings longer than MAXVALUE
 *
 * technically this doesn't reverse a string exactly:
 * it still places '\n' at the end of a reversed string
 * which might not be what's wanted
*/
void reverse(char s[], int len)
{
	int i, j;
	char reversed_string[len];

	j = 0;
	for (i = len - 1; i >= 0; --i) {
		if (s[i] == '\n') continue;
		reversed_string[j] = s[i];
		++j;
	}

	reversed_string[j] = '\n';

	for (i = 0; i <= j; ++i)
		s[i] = reversed_string[i];

	s[i+1] = '\0';
}

int main()
{
	int len;
	char line[MAXLINE];

	while ((len = read_line(line, MAXLINE)) > 0) {
		reverse(line, len);
		printf("%s", line);
	}
}
