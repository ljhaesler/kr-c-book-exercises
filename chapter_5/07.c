#include <stdio.h>

#define MAXLINES 	5000
#define MAXLEN		1000

int getline_a(char *s, int lim)
{
	char *start = s;
	int c;

	while(--lim && (c = getchar()) != EOF) {
		*s++ = c;
		if (c == '\n')
			break;
	}

	*s = '\0';
	return s - start;
}

/* readlines: read input lines */
int readlines(char *lineptr[], int maxlines, char *store)
{
	int len, nlines;
	char *p, line[MAXLEN];
	p = line;

	nlines = 0;
	while ((len = getline_a(line, MAXLEN)) > 0)
		if (nlines >= maxlines)
			return -1;
		else {
			line[len-1] = '\0';
			lineptr[nlines++] = store;
			for (p = line; len > 0; len--)
				*store++ = *p++;
		}
	return nlines;
}

void writelines(char *lineptr[], int nlines)
{
	while (nlines-- > 0)
		printf("%s\n", *lineptr++);
}


int main(void)
{
	int nlines;
	char *lineptr[MAXLINES];
	char store[MAXLINES * MAXLEN];

	if ((nlines = readlines(lineptr, MAXLINES, store)) >= 0)
		writelines(lineptr, nlines);
	else
		return 1;
}
