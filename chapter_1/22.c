/*
 * exercise 1-22
 * write a program to `fold` long input lines
 * into two or more shorter lines, after the last
 * non-blank character that occurs before the n-th
 * column of input
*/

#import <stdio.h>

#define COLUMN 10	// the column at which the line will be `folded`
#define MAXLINE 200	// the max size of the buffer. ensure that MAXLINE > COLUMN
#define TABSTOP 8	// if the `fold` program encounters a tab, it treats it as X columns

/*
 * the most straightforward way of reading from stdin for this
 * exercise was to use a buffer: main() -> char buf[MAXLINE]
 *
 * we write to this buffer one char at a time via getchar()
 * and keep track of which index we're writing to with `int pos`
 *
 * when we write to stdout with printf, we need to be wary that
 * printf expects the buffer to be null terminated. Basically,
 * before using printf, we have remember to write a '\0' byte to
 * the very end of the buffer.

 * we then need to flush this buffer after we've written to stdout
 * which entails resetting pos to 0. We don't need to reset any of
 * the values inside the buffer, we just treat it as if it were empty.
*/

/*
 * get_last_blank will search for and return the index value
 * of the first blank character the function
 * comes across, decrementing from a given place value
 *
 * e.x. -> from = 100, decrement from line[99]
 * until a blank character ' ' or '\t' is found.
*/
int get_last_blank(char line[], int from)
{
	int i;
	for (i = from - 1; i >= 0; --i)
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

int find_columns(char line[], int pos)
{
	int columns = 0;
	for (int i = 0; i < pos; i++) {
		if (line[i] == '\t') columns += TABSTOP;
		else columns++;
	}

	return columns;
}

int main()
{
	int pos = 0;
	int c;
	int columns = 0;
	char buf[MAXLINE];

	while ((c = getchar()) != EOF) {
		buf[pos++] = c;
		if (c == '\t') columns += TABSTOP;
		else columns++;

		if (c == '\n') {
			buf[pos] = '\0';
			printf("%s", buf);
			pos = 0;
			columns = 0;
			continue;
		}

		if (columns > COLUMN) {
			// note that buf[pos] currently contains nothing
			// => we must not read from buf[pos]
			int blank = get_last_blank(buf, pos);

			if (blank == -1) {

				/* there was an issue with this branch
				 * where if a line was exactly COLUMN characters long,
				 * ending in a newline, then it would get folded,
				 * even though it didn't need to be.
				 * this is because the logic used to apply when
				 * columns >= COLUMN, and pos/columns were reset to 0.
				 *
				 * to prevent this, we need to 'check' if the char
				 * that follows a string of 10 chars is a newline.
				 *
				 * in order to 'check', we can just run the logic
				 * when columns > COLUMNS instead, which means the
				 * if (c == '\n') branch can run on that 11th char.
				 * If it turns out it wasn't a newline, we backtrack
				 * in this branch => insert the char inside buf[0]
				*/

				buf[pos - 1] = '\0';
				printf("%s-\n", buf);
				pos = 1;
				columns = 1;
				buf[0] = c;
			} else {
				// print all chars inside the buffer until `blank`
				for (int i = 0; i < blank; ++i) putchar(buf[i]);
				putchar('\n');

				pos = move_to_front(buf, blank, pos);
				columns = find_columns(buf, pos);
			}
		}
	}
}
