/*
 * exercise 1-20
 * write a program `detab` that replaces tabs
 * in the input with the proper number of blanks
 * to space to the next tab stop.
*/

#define TABSTOP 6
#define MAXLINE 1000

#import <stdio.h>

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
 * detab will read through a given string
 * the length of this string is required
 *
 * it will copy this string to a new string during the loop
 * if it encounters any '\t' characters
 * it will insert TABSTOP ' ' characters into the new string
 * it then overwrites the old string
 *
 * this function can't handle anything above char[MAXLINE]
 * any string that surpasses MAXLINE will overflow dangerously
 * -> i ought to write these exercises using putchar instead
 * the calls are inherently buffered by the OS anyway
*/
void detab(char s[], int len)
{
	int i, k;
	char detab_string[MAXLINE];

	k = 0;
	for (i = 0; i < len; ++i) {
		if (s[i] == '\t') {
			int tabstops = TABSTOP - (k % TABSTOP);
			for (int j = 0; j < tabstops; ++j)
				detab_string[k + j] = ' ';
			k += tabstops;
		} else {
			detab_string[k] = s[i];
			++k;
		}
	}
	
	for (i = 0; i < k; ++i)
		s[i] = detab_string[i];

	s[i] = '\0';
}

int main()
{
	int len;
	char line[MAXLINE];

	while ((len = read_line(line, MAXLINE)) > 0) {
		detab(line, len);
		printf("%s", line);
	}
}
