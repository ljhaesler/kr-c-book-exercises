/*
 * exercise 3-2
 * using a `switch`, write a function `escape(s,t)` that converts
 * characters like newline and tab into visible escape sequences
 * like `\n` and `\t` as it copies string `t` to `s`.
*/

#import <stdio.h>

void escape(char s[], char t[])
{
	// we assume that the length of `s` is always `> t.length * 2`
	int j = 0;
	for (int i = 0; t[i] != '\0'; i++)
		switch (t[i]) {
			case '\n':
				s[j++] = '\\';
				s[j++] = 'n';
				break;
			case '\t':
				s[j++] = '\\';
				s[j++] = 't';
				break;
			default:
				s[j++] = t[i];
				break;
		}

	s[j] = '\0';
}

int main()
{
	char s[21];
	char t[10] = "\t\tabc\ndef\0";

	escape(s, t);

	printf("final string: %s\n", s);
}
