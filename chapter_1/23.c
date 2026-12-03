/*
 * exercise 1-23
 * write a program to remove all comments from a
 * C program. Ensure quoted string and character
 * constants are handled properly
*/

#import <stdio.h>

#define MAXBUF 1000

/*
 * the logic here is important to pin-down:
 * we can consider four states:
 * - inside quotes
 * - inside a single line comment
 * - inside a multi line comment
 * - inside nothing
 *
 * only one of these four should be 'active' at a time
 *
 * the 'nothing' state is active by default, and is only exited
 * when entering another state.
 *
 * the 'single line' state is activated with a "//", and reverts
 * to 'nothing' when a '\n' is encountered
 *
 * the 'multi line' state is activated with a "/*", and reverts
 * to 'nothing' when this same string is reversed
 *
 * the 'quotes' state is activated with a '"', and reverts to
 * 'nothing' when another '"' is encountered.
 *
*/

int flush_buffer(char buf[], int to)
{
	buf[to] = '\0';
	printf("%s", buf);
	return 0;
}

/*
 * issues with the current implementation:
 * - if a single line comment occurs on a line
 *   that's only whitespace, the line isn't deleted,
 *   and the whitespace is preserved
 * - this also occurs for multi-line comments
 * - newlines after a single line comment disappear
 * - newlines after a multi-line comment that only spans
 *   one line disappear
 * - nothing prints on EOF, so the last comment encountered
 *   will end the stream
 * - a '"' will enter the program into 'quotes' mode
 * - escaped quotes '\"' aren't handled
*/

int main()
{
	int quotes, single, multi; // three states, 'nothing' is default
	int pos, q_pos, c;
	char buf[MAXBUF];
	char q_buf[MAXBUF];

	q_pos = pos = quotes = single = multi = 0;

	while ((c = getchar()) != EOF) {
		if (quotes == 1) {
			buf[pos++] = c;
			if (c == '"')
				quotes = 0;
			if (pos == MAXBUF)
				pos = flush_buffer(buf, pos);

		} else if (single == 1) {
			if (c == '\n')
				single = 0;

		} else if (multi == 1) {
			q_buf[q_pos++] = c;
			if (q_pos > 1 && c == '/' && q_buf[q_pos-2] == '*') {
				multi = 0;
				q_pos = 0;
			} else if (q_pos == MAXBUF) {
				q_pos = 1;
				q_buf[0] = c;
			}

		} else { // our 'nothing' state
			buf[pos++] = c;
			if (pos > 1) {
				if (c == '*' && buf[pos-2] == '/') {
					pos = flush_buffer(buf, pos-2);
					multi = 1;
				}
				else if (c == '/' && buf[pos-2] == '/') {
					pos = flush_buffer(buf, pos-2);
					single = 1;
				}
			}

			if (c == '"')
				quotes = 1;

			if (pos == MAXBUF) {
				flush_buffer(buf, pos-1);
				buf[0] = c;
				pos = 1;
			}
		}
	}
}
