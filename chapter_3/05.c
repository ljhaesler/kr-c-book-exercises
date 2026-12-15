/*
* exercise 3-5
* write the function `itob(n,s,b)` that converts the integer
* `n` into a base `b` character representation in the string
* `s`. For example, `itob(n,s,16)` formats `n` as a hexadecimal
* integer in `s`.
*/

/*
 * the highest base we can really handle here is 36
 * -> 0-9 + A-Z
 * Which are encoded in ASCII from:
 * 0x30 to 0x39
 * 0x41 to 0x5a
 *
 * I think the simplest thing to do is take the `% b` value
 * and subtract 10. Then if it's a negative value, perform:
 * ((n % b) - 10) + ':' (0x3a)
 * and if it's >= 0:
 * ((n % b) - 10) + 'A'
*/

#include <stdio.h>
#include <string.h>

void reverse(char s[])
{
	int c, i, j;

	for (i = 0, j = strlen(s)-1; i < j; i++, j--) {
		c = s[i];
		s[i] = s[j];
		s[j] = c;
	}
}

void itob(int n, char s[], int b)
{
	int i, sign;

	sign = n;
	i = 0;
	
	do {
		int hold = n % b;
		if (hold < 0) hold = -hold;
		hold -= 10;

		char c = (hold < 0) ? hold + ':' : hold + 'A';
		s[i++] = c;

		printf("%d:\theld value: %d\n\tfound char: %c\n", i, hold, c);
	}
	while ((n /= b) != 0);
	
	if (sign < 0)
		s[i++] = '-';

	s[i] = '\0';

	reverse(s);
}

int main()
{
	int n, b;

	n = 6543210;
	b = 2;
	char s[100];

	itob(n, s, b);

	printf("int %d in base %d: %s\n", n, b, s);
}
