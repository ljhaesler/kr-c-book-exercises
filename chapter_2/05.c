/*
 * exercise 2-5
 * write the function `any(s1,s2)` which returns the
 * first index in a string `s1` where any character from
 * the string `s2` occurs, or -1 if `s1` contains no
 * characters from `s2`
*/

/*
 * this is fundamentally just a simpler version
 * of the previous exercise.
*/

#import <stdio.h>

int any(char s1[], char s2[])
{
	int i, j;

	for (i = 0; s1[i] != '\0'; i++)
		for (j = 0; s2[j] != '\0'; j++)
			if (s1[i] == s2[j])
				return i;

	return -1;
}

int main()
{
	char s1[] = "sdklfjaf\0";
	char s2[] = "j\0";

	int i = any(s1, s2);

	printf("char at index: %d\n", i);
}
