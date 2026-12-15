/*
 * exercise 5-1
 * `getint` currently treats a `+` or `-` not followed by
 * a digit as a valid representation of zero. Fix it to push
 * this character back on the input
*/

/*
 * an important thing to note here is the use of `getchar()`
 * and `ungetc()`. `getchar()` explicitly performs operations
 * on stdin, whereas `ungetc()` 'only' performs operations on
 * a `FILE *` stream. In reality, in C, stdin *is* a file stream,
 * which is why we can use both of these function on stdin.
 * We just have to specify stdin to `ungetc()`
*/

#include <stdio.h>
#include <ctype.h>

/* getint: get next integer from input into *pn */
int getint(int *pn)
{
	int c, sign;

	while (isspace(c = getchar())) {/* do nothing */}
	if (!isdigit(c) && c != EOF && c != '+' && c != '-') {
		ungetc(c, stdin);
		return 0;
	}

	sign = (c == '-') ? -1 : 1;
	/*
	 * so by default the int here gets set to 0: `*pn = 0`
	 * even if the char that follows '+' || '-' isn't a digit
	 * the simplest fix is to check the char after a '+' || '-'
	 * to ensure it's a digit.
	 *
	 * The exercise doesn't really specify what else to do other
	 * than 'push such a character back on the input', so I will
	 * simply return 0 if this char isn't a digit
	*/
	if (c == '+' || c == '-') {
		int n = getchar();
		if (isdigit(n))
			c = n;
		else {
			/*
			 * so the C standard actually only ensures one single
			 * char of 'pushback' per stream. Two `ungetc()` calls in
			 * a row is therefore undefined behavior. It will
			 * work on most implementations of the C standard, but will
			 * inevitably break on some
			*/
			ungetc(n, stdin);
			ungetc(c, stdin);
			return 0;
		}
	}

	for (*pn = 0; isdigit(c); c = getchar())
		*pn = 10 * *pn + (c - '0');
	*pn *= sign;
	
	if (c != EOF)
		ungetc(c, stdin);

	return c;
}

int main(void)
{
	int len = 4;
	int i_a[len];

	for (int i = 0; i < len; i++) {
		if (getint(&i_a[i]))
			printf("int from stdin: %d\n", i_a[i]);
	}
}
