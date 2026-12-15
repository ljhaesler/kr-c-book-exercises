/*
 * exercise 5-2
 * write a function `getfloat`, the floating-point analog
 * of `getint`. Decide what type `getfloat` should return
 * as its function value.
*/

/*
 * returning an int is the logical extension to the `getint`
 * implementation. `getint` returns 0 when the input is not
 * an int, and the char's int value when there's no longer an
 * int to parse.
*/

#include <stdio.h>
#include <ctype.h>

int getfloat(float *pn)
{
	/*
	 * so this implementation does actually work as intended
	 * even though an input such as `333.333` will output
	 * `333.332977`. This is due to the limits of floating point
	 * precision.
	 *
	 * essentially, a float is allocated 23-bits to store a fractional
	 * value between two exponents. 23-bits can only store 2^23 unique values,
	 * and the exponent value of a float is a power of two. Therefore,
	 * if we find the exponent values between which our float is situated:
	 * -> 2^8 <= 333.333 < 2^9
	 *
	 * And we know that our fraction bits can only encode 2^23 values
	 * between 2^8 and 2^9, we can find our max precision:
	 * (2^9-2^8)/2^23 = ~0.00003052 = 2^-15
	 *
	 * Essentially, in order for our float to be stored 'perfectly', it
	 * must be some value between 256 and 511.99999..., that is also a multiple
	 * of `2^-15`, which `333.333` is not.
	*/
	int c, sign;

	while (isspace(c = getchar())) {}
	// we expect that no inputs start with a '.', e.g: ".332211"
	if (!isdigit(c) && c != EOF && c != '+' && c != '-') {
		ungetc(c, stdin);
		return 0;
	}

	sign = (c == '-') ? -1 : 1;

	if (c == '+' || c == '-') {
		int n = getchar();
		if (isdigit(n))
			c = n;
		else {
			ungetc(n, stdin);
			ungetc(c, stdin);
			return 0;
		}
	}

	for (*pn = 0; isdigit(c); c = getchar())
		*pn = 10 * *pn + (c - '0');

	printf("current char: %c\n", c);
	

	if (c == '.') {
		c = getchar();

		if (isdigit(c))
			for(int i = 10; isdigit(c); c = getchar(), i *= 10)
				*pn += (float)(c - '0') / i;
		else
			ungetc(c, stdin);
	}

	*pn *= sign;

	if (c != EOF)
		ungetc(c, stdin);

	return c;
}

int main(void)
{
	int len = 4;
	float f_a[len];

	for (int i = 0; i < len; i++)
		if (getfloat(&f_a[i]))
			printf("float from stdin: %f\n", f_a[i]);

}
