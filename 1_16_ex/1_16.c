/*
 * exercise 1-16
 * revise the main routine of the longest-line program
 * so it will correctly print the length of
 * arbitrary long input lines
 * and as much as possible of the text
*/

#include <stdio.h>
#define MAXLINE 1000 /* maximum input line length */

/* getline: read a line into s, return length */
int get_line(char s[], int lim)
{
	int c, i;
	for (i=0; i < lim-1 && (c=getchar())!=EOF && c!='\n'; ++i)
		s[i] = c;
	if (c == '\n') {
		s[i] = c;
		++i;
	}

	s[i] = '\0';
	return i;
}

/* copy: copy 'from' into 'to'; assume to is big enough */
void copy(char to[], char from[])
{
	int i;
	i = 0;

	while ((to[i] = from[i]) != '\0') ++i;
}

/* print the longest input line */
int main()
{
	int len; /* current line length */
	int max; /* maximum length seen so far */

	char line[MAXLINE]; /* current input line */
	char longest[MAXLINE]; /* longest line saved here */

	max = 0;

	while ((len = get_line(line, MAXLINE)) > 0) {

		int total = len; // length of the whole line so far
		char start[MAXLINE]; // space for the start of a long line

		copy(start, line);

		while(line[len - 1] != '\n') {
			len = get_line(line, MAXLINE);
			if (len == 0) break;
			else total += len;
		}

		if (total > max) {
			max = total;
			copy(longest, start);
		}
	}


	if (max > 0) {
		printf("%s\n", longest);
		printf("Length: %d", max);
	}
	return 0;
}


