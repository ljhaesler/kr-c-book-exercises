/*
 * exercise 1-24
 * write a program to check a C program for rudimentary
 * syntax errors, like unmatched parentheses, brackets,
 * and braces. Single and double quotes, escape sequences,
 * and comments should also be handled.
*/

#import <stdio.h>
#import <stdlib.h>

#define CODE	0
#define CHAR	1
#define STRING	2
#define SINGLE	3
#define MULTI	4

/*
 * so there's a bit more logic here to handle than in
 * the previous exercise. The main problems to work around are:
 * - if we are inside of a string, we have to ignore all
 *   brackets, parentheses, braces, slashes, ...
 *   until that string ends.
 * - if we are inside of a comment, the same logic applies
 * - brackets, braces, and parentheses can be nested in
 *   many different ways
 * - they can also be nested around comments/strings
 * - as with before, an escaped char mustn't end a string.
 *
 * I think that we can reuse a lot of the logic that was used in
 * the previous exercise, and add bracket/parentheses/braces counting.
 *
 * we also only need to write to stdout when we
 * encounter a definite error
*/

/*
 * ideally, braces/brackets/parentheses should be handled by a stack
 * instead of just counting them: currently [(]) returns no error.
 *
 * i'm not going to implement this logic, the book has yet to
 * introduce pointers or structs, and without knowledge of either I'm not
 * going to try implementing stack logic.
 */

int main()
{
	int p, c, state, real_escape;
	state = real_escape = 0;

	int brackets, parentheses, braces, line, pos;
	brackets = parentheses = braces = 0;
	line = pos = 1;

	int s_line, s_pos;
	s_line = s_pos = 0;

	p = getchar();

	
	if (p == EOF) exit(0);
	else if (p == '"') state = STRING;
	else if (p == '\'') state = CHAR;
	else if (p == '{') braces++;
	else if (p == '[') brackets++;
	else if (p == '(') parentheses++;
	else if (p == '}') {
		printf("ERROR: Unexpected symbol '}' starting at line {%d} position {%d}.\n", line, pos);
		exit(1);
	}
	else if (p == ']') {
		printf("ERROR: Unexpected symbol ']' starting at line {%d} position {%d}.\n", line, pos);
		exit(1);
	}
	else if (p == ')') {
		printf("ERROR: Unexpected symbol ')' starting at line {%d} position {%d}.\n", line, pos);
		exit(1);
	}

	while ((c = getchar()) != EOF) {

		switch (state) {
			case CODE:
				if (c == '/' && p == '/') {
					s_line = line;
					s_pos = pos-1;
					state = SINGLE;
					break;
				}
				else if (c == '*' && p == '/') {
					s_line = line;
					s_pos = pos-1;
					c = ' ';
					state = MULTI;
					break;
				}
				else if (c == '"') {
					s_line = line;
					s_pos = pos;
					state = STRING;
				}
				else if (c == '\'') {
					s_line = line;
					s_pos = pos;
					state = CHAR;
				}
				else if (c == '{') braces++;
				else if (c == '[') brackets++;
				else if (c == '(') parentheses++;
				else if (c == '}') braces--;
				else if (c == ']') brackets--;
				else if (c == ')') parentheses--;
			break;

			case STRING:
				if (c == '"' && !real_escape) state = CODE;
			break;

			case CHAR:
				if (c == '\'' && !real_escape) state = CODE;
			break;

			case MULTI:
				if (c == '/' && p == '*') state = CODE;
				if (c == '*' && p == '/')
						printf("WARNING: '/*' within multiline comment starting at line {%d} position {%d}.\n", line, pos);
			break;

			case SINGLE:
				if (c == '\n') state = CODE;
			break;
		}

		if (braces < 0) {
			printf("ERROR: Unexpected symbol '}' starting at line {%d} position {%d}.\n", line, pos);
			exit(1);
		} else if (parentheses < 0) {
			printf("ERROR: Unexpected symbol ')' starting at line {%d} position {%d}.\n", line, pos);
			exit(1);
		} else if (brackets < 0) {
			printf("ERROR: Unexpected symbol ']' starting at line {%d} position {%d}.\n", line, pos);
			exit(1);
		}

		if (c == '\\') real_escape = !real_escape;
		else real_escape = 0;
		
		if (c == '\n') {
			line++;
			pos = 0;
		}
		else pos++;

		p = c;
	}

	if (state == STRING) {
		printf("ERROR: Unterminated string starting at line {%d} position {%d}.\n", s_line, s_pos);
		exit(1);
	} else if (state == CHAR) {
		printf("ERROR: Unterminated char starting at line {%d} position {%d}.\n", s_line, s_pos);
		exit(1);
	} else if (state == MULTI) {
		printf("ERROR: Unterminated multi-line comment starting at line {%d} position {%d}.\n", s_line, s_pos);
		exit(1);
	} else if (braces > 0) {
		printf("ERROR: {%d} unclosed braces at EOF.\n", braces);
		exit(1);
	} else if (brackets > 0) {
		printf("ERROR: {%d} unclosed brackets at EOF.\n", brackets);
		exit(1);
	} else if (parentheses > 0) {
		printf("ERROR: {%d} unclosed parentheses at EOF.\n", parentheses);
		exit(1);
	} else {
		printf("No errors found.\n");
		exit(0);
	}
}
