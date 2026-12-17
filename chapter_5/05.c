/*
 * exercise 5-5
 * write the versions of the library functions
 * `strncpy`, `strncat`, and `strncmp`, which each
 * operate on at most the first `n` characters of their
 * given argument strings.
*/

/*
 * `strncpy(s,ct,n)`: copy at most `n` characters of string
 * `ct` to `s`; return `s`. Pad with '\0`s if `ct` has fewer
 * than `n` characters.
*/

#include <stdio.h>

char *strncpy(char *s, char *ct, int n)
{
	// we assume `s` has enough space allocated -> s >= n
	
	char *start = s;
	
	/*
	 * an overflow read could occur here:
	 *
	 * imagine `*ct = "abcde"` with no trailing '\0'
	 * if n == 4, we reach n == 0 and ct[4]
	 * and then proceed to check if ct[5] != '\0'
	 *
	 * swapping the `&&` expression would fix this:
	 * `n > 0 && *ct != '\0'`
	 * additionally, because writing `*ct` would return 0
	 * when `*ct == '\0'`, and writing `n` would return 0
	 * when `n == 0`, then even simpler would be:
	 *
	 * `n && *ct`
	 *
	 * The exception to this would be if `n < 0`: a negative
	 * value does not return 0, so the loop would continue
	 * until a '\0' value that might not exist is found.
	 *
	 * this is why the real `strncat` function defines `n`
	 * as a `size_t` (differs from `unsigned int` in portability
	 * and size, but `unsigned int` would also work here)
	*/
	for ( ; *ct != '\0' && n > 0; n--)
		*s++ = *ct++;

	/*
	 * the `*ct == '\0'` check here is redundant.
	 * if `n > 0` is still the case after the previous loop
	 * then we know `*ct` must have hit a '\0':
	 *
	 * just `n > 0` would suffice
	*/
	for ( ; *ct == '\0' && n > 0; n--)
		*s++ = '\0';

	/*
	 * simply returning `s` here returns a pointer to the
	 * *end* of `s`. we need to store a pointer to the beginning
	 * of `s` => `char *start`.
	*/
	return start;
}

/*
 * `strncat(s,ct,n)`: concatenate at most `n` characters of
 * string `ct` to string `s`, terminate `s` with '\0'; return
 * `s`.
*/

char *strncat(char *s, char *ct, unsigned int n)
{
	// we assume `*s` has enough space allocated and ends in '\0'
	char *start = s;
	
	/*
	 * the use of `*s++` here is wrong, and the compiler points
	 * it out: expression result unused.
	 * the issue being that using `*` will return the value
	 * stored at that address, but nothing is there to use it.
	 *
	 * the pointer will still increment, but only after the unused
	 * value has been returned, so it still technically 'works'.
	*/
	while (*s)
		*s++;
	for ( ; n && *ct; n--)
		*s++ = *ct++;
	*s = '\0';

	return start;
}

/*
 * `strncmp(cs,ct,n)`: compare at most `n` characters of string
 * `cs` to string `ct`; return `<0` if `cs<ct`, `0` if `cs==ct`,
 * or `>0` if `cs>ct`.
*/

int strncmp(char *cs, char *ct, unsigned int n)
{
	// we assume `*cs` is shorter than `*ct` and ends in '\0'
	int cmp;

	/*
	 * so this implementation has a few issues:
	 * 1. there's the potential for differences to cancel
	 *    eachother out. "ab" and "ba" will return 0.
	 * 2. if one string is a prefix of another, and `n` is
	 *    equal to the longer of those two strings, then
	 *    "a" and "ab" will return 0 when "a" < "ab"
	 *
	 * the simplest fix for this is to return as soon as
	 * the loop hits a `*cs != *ct` condition.
	*/

	for (cmp = 0; n && *cs; n--)
		cmp += (*cs++ - *ct++);

	return cmp;
}

int strncmp_fixed(char *cs, char *ct, unsigned int n)
{
	for ( ; n && *cs && *cs == *ct; n--, cs++, ct++)
		;

	/*
	 * if the previous loop quit because `n == 0`, then we
	 * know that everything that was compared is the same.
	 * => return 0
	 *
	 * otherwise, the loop must have quit because either
	 * `*cs == '\0'` or `*cs != *ct`
	 * in which case, we can subtract the currently held
	 * value at `cs` from `ct` and return that.
	 *
	 * because some systems encode with signed chars,
	 * we want to convert them into unsigned chars first.
	*/
	if (n == 0)
		return 0;
	return (unsigned char)*cs - (unsigned char)*ct;
}

int main(void)
{
	char s[21] = "zxcvbn";
	char *ct = "abc";
	int n = 4;

	strncpy(s, ct, n);
	
	printf("final copied string: %s\n", s);

}

