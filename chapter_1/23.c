/*
 * exercise 1-23
 * write a program to remove all comments from a
 * C program. Ensure quoted string and character
 * constants are handled properly
*/

#import <stdio.h>
#import <stdlib.h>

#define MAXBUF 1000

/*
 * the logic here is important to pin-down:
 * we can consider five states:
 * - inside a string
 * - inside a single line comment
 * - inside a multi line comment
 * - inside a char (a single character, ex: 'c')
 * - inside real code
 *
 * only one of these four should be 'active' at a time
 *
 * the 'code' state is active by default, and is only exited
 * when entering another state.
 *
 * the 'single line' state is activated with a "//", and reverts
 * to 'code' when a '\n' is encountered
 *
 * the 'multi line' state is activated with a "/*", and reverts
 * to 'code' when this same string is reversed
 *
 * the 'string' state is activated with a '"', and reverts to
 * 'code' when another '"' is encountered.
 *
 * the 'char' state is activated with a '\'' and reverts to
 * 'code' when another '\'' is encountered
 *
 * for the 'string' and 'char' state, there is also the question
 * of escape sequences to take into account:
 * "\"" should end on the final '"', and not the second.
 * '\'' should also end on the final ', and not the second.
 *
*/


#define CODE	0
#define CHAR	1
#define STRING	2
#define SINGLE	3
#define MULTI	4


int main()
{
	int p, c, state, real_escape;
	state = real_escape = 0;

	p = getchar();
	
	if (p == EOF) exit(0);
	else if (p == '"') state = STRING;
	else if (p == '\'') state = CHAR;

	while ((c = getchar()) != EOF) {
		switch (state) {

			case CODE:
				if (c == '/' && p == '/') {
					state = SINGLE;
					break;
				}
				else if (c == '*' && p == '/') {
					state = MULTI;
					c = ' ';
					break;
				}
				else if (c == '"') {
					state = STRING;
				}
				/*
				 * STRING =/= CHAR
				 * a string must wait for a '"' to end
				 * a quote waits for a '\'' instead.
				*/
				else if (c == '\'') {
					state = CHAR;
				}

				putchar(p);
			break;

			case STRING:
				if (c == '"' && !real_escape) {
					state = CODE;
				}

				putchar(p);
			break;

			case CHAR:
				if (c == '\'' && !real_escape) {
					state = CODE;
				}

				putchar(p);
			break;


			case MULTI:
				if (c == '/' && p == '*') {
					state = CODE;
					c = ' ';
				}
			break;

			case SINGLE:
				if (c == '\n') {
					state = CODE;
				}
			break;


		}

		if (c == '\\') real_escape = !real_escape;
		else real_escape = 0;

		p = c;
	}
	
	if (state == CODE || state == STRING || state == CHAR) putchar(p);
}
