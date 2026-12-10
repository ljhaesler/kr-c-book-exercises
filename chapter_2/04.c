/*
 * exercise 2-4
 * write an alternative version of `squeeze(s,c)`:
 * `squeeze(s1,s2)` that deletes each character in string `s1`
 * that matches any character in string `s2`
*/

/*
 * void squeeze(char s[], int c)
 *{
 *	int i, j;
 *	for (i = j = 0; s[i] != '\0'; i++)
 *		if (s[i] != c)
 *			s[j++] = s[i];
 *	s[j] = '\0';
 *}
*/

/*
 * the simplest, 'inefficient' way of doing this is by simply
 * looping over `s2` for each character in `s1`
 * -> O(n^2)
 *
 * the logic for my initial implementation is overly complicated:
 * the inner `s2` implements logic to exit early, by essentially writing
 * the next char `s1[i+1]` to a position `k` whenever `s1[i]` matches a
 * char inside `s2`. If nothing matches, the current char `s1[i]` is written
 * to the position `k`.
 *
 * This only works if `k` is only incremented when `s1[i]` doesn't match
 * a char inside `s2`. So in order to do this, I increment on every char
 * inside `s1`, and decrement when `s1[i]` matches a char in `s2`.
 * Additionally, on every loop, `s1[i]` has to be written to position `k`
 * for every char inside `s2`, which is a lot of extra work.
 *
 * fundamentally, we could just wait for the entire loop to finish,
 * and then decide whether or not we should keep the char.
*/

#import <stdio.h>

void squeeze(char s1[], char s2[])
{
	int i, j, k;
	for (i = k = 0; s1[i] != '\0'; i++) {
		for (j = 0; s2[j] != '\0'; j++) {
			if (s1[i] == s2[j]) {
				s1[k--] = s1[i+1];
				break;
			}
			else
				s1[k] = s1[i];
		}
		k++;
	}

	s1[k] = '\0';
}

void simpler_squeeze(char s1[], char s2[])
{
	int i, j, k;
	for (i = k = 0; s1[i] != '\0'; i++) {
		for (j = 0; s2[j] != '\0'; j++)
			if (s1[i] == s2[j]) break;

		if (s2[j] == '\0') s1[k++] = s1[i];
	}

	s1[k] = '\0';
}

int main()
{
	char s1[] = "eabccceeecalskdjflkjccce\0";
	char s2[] = "abcd\0";
	char s3[] = "eabccceeecalskdjflkjccce\0";
	squeeze(s1, s2);
	simpler_squeeze(s3, s2);

	printf("final string: %s\n", s1);
	printf("final string (simpler): %s\n", s3);
}
