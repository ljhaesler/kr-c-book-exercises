/*
 * exercise 3-4
 * in a two's complement number representation, the function
 * `itoa` does not handle the largest negative number, that is,
 * the value of `n` equal to -(2^(wordsize-1)).
 * modify `itoa` to print that value correctly, regardless of
 * the machine on which it runs
*/

/*
 * in a two's complement system, the largest negative value for
 * a given word-size `n` will always be:
 * `(~0 << n-1)`
 * so for a word-size of 8: `(~0 << 7) = 1000 0000 = -128
 * the largest positive value for a given word-size `n` will always be:
 * `(~0 >> 1)`
 * therefore, for a word-size of 8: `(~0 >> 1) = 0111 1111 = 127`
 *
 * note that the largest negative number has no positive equivalent:
 * that's the issue occuring here
*/

#include <stdio.h>
#include <string.h>

/* reverse: reverse string s in place */
void reverse(char s[])
{
	int c, i, j;

	for (i = 0, j = strlen(s)-1; i < j; i++, j--) {
		c = s[i];
		s[i] = s[j];
		s[j] = c;
	}
}

/* itoa: convert n to characters in s */
void itoa(int n, char s[])
{
	int i, sign;

	if ((sign = n) < 0) /* record sign */
		n = -n; /* make n positive */

	i = 0;
	do { /* generate digits in reverse order */
		s[i++] = n % 10 + '0'; /* get next digit */
	} while ((n /= 10) > 0); /* delete it */

	if (sign < 0)
		s[i++] = '-';

	s[i] = '\0';
	reverse(s);
}

/* itoa_2: convert n to characters in s, including the largest
 * negative value
*/
void itoa_2(int n, char s[])
{
	int i, sign;

	sign = n;
	i = 0;

	/*
	 * the simplest fix here is realising that making `n` positive
	 * is what's causing problems. Instead, we can run our `% 10`
	 * operations on `n` even if it's negative, and only flip the
	 * modulo values if they're negative
	*/
	do {
		int hold = n % 10;
		s[i++] = hold < 0 ? -hold + '0': hold + '0';
	} while ((n /= 10) != 0);

	if (sign < 0)
		s[i++] = '-';

	s[i] = '\0';
	reverse(s);
}

int main()
{
	int size, word;

	// find the word size of an int for this computer
	for (size = 0, word = 1; word != 0; size++)
		word <<= 1;

	// find the largest negative value for this computer
	int i = ~0 << (size - 1);

	char s[200];

	itoa_2(i, s);

	printf("int %d as a string: %s\n", i, s);
}



