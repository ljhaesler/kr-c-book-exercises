/*
 * exercise 5-4
 * write the function `strend(s,t)` which returns `1` if
 * the string `t` occurs at the end of string `s`, else `0`
*/

#include <stdio.h>

int strend(char *s, char *t)
{
	/*
	 * the most straightforward way to implement this function
	 * is by finding the length of both `s` and `t`, and then
	 * comparing each char starting at (s - len_t)
	*/

	int i, j;

	for (i = 0; *s != '\0'; s++, i++) {}
	for (j = 0; *t != '\0'; t++, j++) {}

	if (j > i)
		return 0;

	s -= j;
	t -= j;

	/*
	 * so there's an issue with this while loop, where if
	 * `t` is an empty string, then (*s++ == *t++) is ('\0' == '\0')
	 * and they are both incremented and could end up causing an overflow
	 *
	 * again, the issue is with the increment occuring even if the
	 * expression evaluates to false.
	 *
	 * a fix would be:
	 * for ( ; *s == *t; s++, t++)
	 * which only increments if the expression evaluates to true
	*/
	while (*s++ == *t++)
		if (*s == '\0')
			return 1;

	return 0;
}

int main(void)
{
	char *s = "abcdefg";
	char *t = "";

	int i = strend(s, t);
	
	printf("%s ends with %s: %d\n", s, t, i);
}
