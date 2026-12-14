/*
 * exercise 2-10
 * rewrite the functon `lower`, which converts upper case
 * letters to lower case, with a conditional expression
 * instead of `if-else`
*/

/*
 * lower: convert c to lower case; ASCII only
 *
 * int lower(int c)
 * {
 *	if (c >= 'A' && c <= 'Z')
 *		return c + 'a' - 'A';
 *	else
 *		return c;
 * }
*/

#import <stdio.h>

int lower(int c)
{
	return (c >= 'A' && c <= 'Z') ? c + 'a' - 'A' : c;
}

int main()
{
	char c = 'F';

	char lower_c = lower(c);
	printf("Lowercase of %c is %c\n", c, lower_c);
}
