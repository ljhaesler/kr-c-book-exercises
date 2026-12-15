/*
 * exercise 5-3
 * write a pointer version of the function `strcat`:
 * `strcat_p(s,t)` copies the string `t` to the end of `s`
*/

#include <stdio.h>

/* strcat_a: concatenate t to end of s; s must be big enough */
void strcat_a(char s[], char t[])
{
	int i, j;

	i = j = 0;
	while (s[i] != '\0')
		i++;

	while ((s[i++] = t[j++]) != '\0') {/* copy t */}
}

/*
 * so fundamentally, `void strcat_p(char s[], char t[])` and
 * `void strcat_p(char *s, char *t)` are identical. When a function
 * that takes an array as an argument is called, the array is never
 * passed to the function, only ever the first address of the array:
 * 
 * strcat_p(s, t) is the exact same as strcat_p(&s[0], t)
*/

void strcat_p(char *s, char *t)
{
	/*
	 * note the use of `*(s++ - 1)`. This is necessary because of
	 * `while (*s++)`. A while breaks when its conditional expression
	 * evaluates to 0, and in this case, when *s == '\0', it breaks,
	 * but it will still increment. *s will therefore point to *after*
	 * the '\0', which isn't what we want.
	 *
	 * A more explicit implementation is simply:
	 * while (*s)
	 *	s++;
	 *
	 * It's also important to be aware of the exact order of operations
	 * here:
	 * 1. `s++` gives the current address to the current expression
	 *    and *plans* to increment after the expression has been evaluated
	 * 2. therefore `*s++` evaluates to the character currently at `*s`,
	 *    without any incrementation.
	 * 3. this is why we write `*(s++ - 1)`, `s - 1` is evaluated,
	 *    then the address at `*(s - 1)` is evaluated to its value,
	 *    and, finally, `s` is incremented
	*/
	while (*s++) {/* find end of s */}
	while ((*(s++ - 1) = *t++)) {/* copy t */}
}

int main(void)
{
	char s[11] = "abcde";
	char *t = "fghij";

	strcat_p(s, t);

	printf("%s\n", s);
}

