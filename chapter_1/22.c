/*
 * exercise 1-22
 * write a program to `fold` long input lines
 * into two or more shorter lines, after the last
 * non-blank character that occurs before the n-th
 * column of input
*/

#import <stdio.h>

#define COLUMN 30	// the column at which the line will be `folded`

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
 * will search for and return the index value
 * of the first blank character the function
 * comes across, decrementing from a given index value
 *
 * e.x. -> from = 100, decrement from line[100]
 * until a blank character ' ' or '\t' is found.
*/
int get_last_blank(char line[], int from)
{
	int i;
	for (i = from; i >= 0; --i)
		if (line[i] == ' ' || line[i] == '\t')
			break;

	return i;
}

int move_to_front(char line[], int from, int to)
{
	int j = 0;

	for (int i = from + 1; i < to; ++i) {
		line[j] = line[i];
		++j;
	}

	return j;
}

void print_to_newline(char line[])
{
	int i = 0;
	while (line[i] != '\n') putchar(line[i++]);
	putchar('\n');
}

int main()
{
	int pos = 0;
	int c;
	char buf[COLUMN];

	while ((c = getchar()) != EOF) {
		if (c == '\n') {
			printf("%s\n", buf);
			pos = 0;
			continue;
		}
		
		if (pos == COLUMN - 1) {
			int blank = get_last_blank(buf, pos);

			if (blank == -1) {
				buf[pos] = '-';
				printf("%s\n", buf);
				pos = 0;
			} else {
				buf[blank] = '\n';
				print_to_newline(buf);
				pos = move_to_front(buf, blank, COLUMN);
			}
		}
		
		buf[pos] = c;
		pos++;
	}
}
