/*
 * exercise 5-6
 * rewrite programs from ealier chapters/exercises using
 * pointers instead of array indexing:
 * `getline`, `atoi`, `itoa`, `reverse`, `strindex`, `getop`
*/

#include <stdio.h>
#include <ctype.h>

/* getline: read a line into `s`, return length */
int getline_a(char *s, int lim)
{
	int c, i;

	/*
	 * So a relevant note about the `break` statement:
	 * if a for loop hits a `break`, then `expr3` of a
	 * `for (expr1; expr2; expr3)` loop is never run.
	 *
	 * Therefore, in this loop, `i` is never incremented
	 * if `c == '\n'`. this means that if a line ends in a '\n'
	 * (most do), then the return value will always be off
	 * by 1.
	 *
	 * Worse, if an empty line is present, just a '\n' char,
	 * then the return value will be 0, meaning EOF.
	*/

	for (i=0; i < lim-1 && (c = getchar())!=EOF; i++) {
		*s++ = c;
		if (c == '\n')
			break;
	}

	*s = '\0';
	return i;
}

int getline_fixed (char *s, int lim)
{
	char *start = s;
	int c;

	/*
	 * so in this version we store the start point of `*s`
	 * and proceed to increment it as we like, because the final
	 * length of `s` will always be at `s - start`.
	 *
	 * additionally, we expect `lim` to always be one larger than the
	 * max index of `*s`. for example, if `lim = 10`, we should read the
	 * first 9 indices of `*s` (0 -> 8), and place a `\0` at index 9.
	 * therefore, by decrementing `lim` before the while expression is
	 * evaluated: `--lim`, we can ensure that if `lim = 1`, we break and
	 * insert a '\0' before returning.
	 *
	 * additionally, `--lim` on its own will break the function if `lim <= 0`
	 * so we expect a `lim > 0` value. To fix this, we could throw an error
	 * when `lim == 0`, and ensure an `unsigned int lim`.
	 *
	 * an even more succinct while loop could assign `*s++ = c` and check
	 * for a `!= \n` atthe same time:
	 *
	 * -> `--lim && (c = getchar()) != EOF && (*s++ = c) != '\n'`
	 * this does everything we need it to do in a single line
	*/

	while (--lim && (c = getchar()) != EOF) {
		*s++ = c;
		if (c == '\n')
			break;
	}

	*s = '\0';

	return s - start;
}

/* atoi: convert s to integer */
int atoi(char *s) {
	int n;

	for (n = 0; *s >= '0' && *s <= '9'; s++)
		n = n * 10 + (*s - '0');

	return n;
}

/* itoa: convert n to characters in s */

/*
 * So the book suggests solving this exercise using recursion in
 * chapter 4. This method just takes advantage of the LIFO logic
 * inherent in function calls. In reality, we can just write these
 * digits to a stack and pop them off at the end -> LIFO
*/
void itoa(int n, char *s) {
	char stack[200]; // more than large enough
	char *top = stack; // point to bottom of stack
	
	/*
	 * so this way of handling negative values causes an error when
	 * `n == 0`. Basically, if `n == 0`, then s will be an empty string.
	 *
	 * this is where a do-while loop is best used, which allows us to
	 * run a statement before the loop starts. Technically, a for loop
	 * does allow for the same with `expr1`:
	 * `for (expr1; expr2; expr3)`
	 *
	 * which makes the following perfectly valid:
	 * `for (*s++ = '-', *top++ = (n % 10) + '0'; n != 0; n /= 10)
	 *	*top++ = (n % 10) + '0';`
	 *
	 * but it's pretty clear why this isn't used
	*/
	
	/*

	if (n < 0)
		for (*s++ = '-'; n != 0; n /= 10)
			*top++ = -(n % 10) + '0';
	else
		for ( ; n != 0; n /= 10)
			*top++ = (n % 10) + '0';

	*/

	if (n < 0)
		*s++ = '-';
	do {
		int d = n % 10;
		*top++ = (d < 0 ? -d : d) + '0';
	} while (n /= 10);

	while (top > stack)
		*s++ = *--top;

	*s = '\0';
}

/*
 * So the trick here is to notice that we can swap two values
 * at the same time:
 * arr['a','b','c'] -> store 'a', arr[0] = arr[2], arr[2] = 'a'
 * -> reversed
 *
 * the length of our array here is 3, and we can't swap arr[1]
 * we only need `3/2 = 1` (rounded int) loop to reverse the full array:
*/

void reverse(char *s)
{
	char *start = s;
	char c;

	// we assume `s` ends in '\0'
	while (*s)
		s++;

	/*
	 * the previous while loop stopped `s` at a '\0'
	 * so we need to decrement before we start looping
	 * at the same time, we need the current distance between
	 * `s` and `start`
	*/
	while ((s - start) / 2) {
		c = *start;
		*start++ = *--s;
		*s = c;
	}
}

/* strindex: return index of `t` in `s`, `-1` if none */

int strindex(char *s, char *t)
{
	char *t_start = t;
	char *s_start = s;
	char *s_pos;

	/*
	 * So the important thing to note here is we need three pointers:
	 * two starting positions: t_start & s_start
	 * alongside the current position of s: s_pos
	 *
	 * Basically each char inside of s has the potential
	 * to start a full loop over t.
	 * so for each char inside of s, we need to reset t to t_start, and
	 * make a copy of our pointer to s inside s_pos, which we then increment
	 * instead of s.
	 *
	 * if a full loop over t is achieved, then we need to subtract
	 * s_start from wherever s was after we started incrementing from
	 * s_pos.
	*/

	for ( ; *s; s++) {
		for (s_pos = s, t = t_start; *t && *t == *s_pos; t++, s_pos++)
			;
		if (t > t_start && *t == '\0')
			return s - s_start;
	}

	return -1;
}

/* getop: get next character or numeric operand */
int getop(char *s)
{
	int c;
	while (isspace(*s = c = getchar()))
		;

	/*
	 * note the state that the caller function is left with if we don't
	 * terminate s with a '\0' and we return c -> it has no idea how long
	 * s is. We need to ensure that this string ends in '\0' no matter what.
	*/
	*(s+1) = '\0';
	if (!isdigit(c) && c != '.')
		return c;

	if (isdigit(c))
		while (isdigit(*++s = c = getchar()))
			;

	if (c == '.')
		while (isdigit(*++s = c = getchar()))
			;

	*s = '\0';
	if (c != EOF)
		ungetc(c, stdin);

	return '0';
}

int main(void)
{
	char s[] = "abcdefg";
	char t[] = "g";


	int i = strindex(s, t);

	printf("%d\n", i);
}
