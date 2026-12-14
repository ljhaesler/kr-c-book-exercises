/*
 * exercise 3-3
 * write a function `expand(s1,s2)` that expands shorthand
 * notations like `a-z` in the string `s1` into the equivalent
 * complete list `abc...xyz` in `s2`.
 * allow for letter of either case and digits, and handle cases
 * like `a-b-c`, `a-z0-9`, `-a-z`.
 * a leading or trailing `-` is taken literally.
*/

/*
 * basically this exercise wants to expand lists:
 * a-z -> 0x61 - 0x7a
 * A-Z -> 0x41 - 0x5a
 * 0-9 -> 0x30 - 0x39
 *
 * the logic I'd go for is as follows:
 * 1. check if char is a '-'
 * 2. if so, check the chars before and after the '-'
 * 3. if (char before < char after), 
 *    and they are both chars that can be expanded,
 *    then we can expand
 *
 * the exercise doesn't otherwise clarify what should
 * happen when a shorthand can't be expanded, or should be
 * expanded in reverse: `4-d` or `z-a` for example
 * so I won't handle these cases
*/

#import <stdio.h>

void expand(char s1[], char s2[])
{
	int i, j;
	/*
	 * we assume that `s2` is always large enough for the expansion
	 * and that `s1` always contains valid shorthand
	*/
	for (i = 0, j = 0; s1[i] != '\0'; i++) {
		if (s1[i] == '-' && i > 0) {
			char b = s1[i-1];
			char a = s1[i+1];

			if (a == '\0') {
				s2[j++] = s1[i];
				break;
			}
			
			while (b < a-1) {
				/*
				 * the chars before & after our '-' will be inserted
				 * outside of this loop, meaning we have to omit them:
				 * (b < a-1) also ensures we don't try to expand something
				 * that can't be expanded: `a-b-c` for example
				 *
				 * if we know (b < a-1), then if a <= 0x7a, so is b
				 * same for b >= 0x61 when (a-1 > b)
				*/
				if ((b >= 0x61 && a <= 0x7a) ||
					(b >= 0x41 && a <= 0x5a) ||
					(b >= 0x30 && a <= 0x39))
						s2[j++] = ++b;
				else
					break;
			}
		} else {
			s2[j++] = s1[i];
		}
	}

	s2[j] = '\0';
}

int main()
{
	char s1[8] = "-a-b-h-\0";
	char s2[200];

	expand(s1, s2);

	printf("Expanded string: %s\n", s2);
}
