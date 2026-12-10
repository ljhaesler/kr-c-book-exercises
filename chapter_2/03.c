/*
 * exercise 2-3
 * write a function htoi(s)
 * which converts a string of hexadecimal digits
 * into its equivalent integer value.
*/

#import <stdio.h>
#import <math.h>
#import <stdlib.h>

int htoi(char s[])
{
	int result = 0;
	int i, len, start;

	/*
	 * find the length of the string first
	 * we can also use this to check for invalid hex strings
	*/
	if (s[0] == '0' && (s[1] == 'x' || s[1] == 'X'))
		start = 2;
	else start = 0;

	len = 0;
	for (i = start; s[i] != '\0'; i++) {
		char c = s[i];
		if (c >= 'a' && c <= 'f') len++;
		else if (c >= 'A' && c <= 'F') len++;
		else if (c >= '0' && c <= '9') len++;
		else {
			printf("Invalid hex char: %c\nexiting...\n", c);
			exit(1);
		}
	}

	for (i = start; i < start + len; i++) {
		int exp = (len - 1) - (i - start);
		if (s[i] == 'a' || s[i] == 'A')
			result += 10 * pow(16, exp);
		else if (s[i] == 'b' || s[i] == 'B')
			result += 11 * pow(16, exp);
		else if (s[i] == 'c' || s[i] == 'C')
			result += 12 * pow(16, exp);
		else if (s[i] == 'd' || s[i] == 'D')
			result += 13 * pow(16, exp);
		else if (s[i] == 'e' || s[i] == 'E')
			result += 14 * pow(16, exp);
		else if (s[i] == 'f' || s[i] == 'F')
			result += 15 * pow(16, exp);
		else {
			result += (s[i] - '0') * pow(16, exp);
		}
	}

	return result;
}

int main()
{
	char s[] = "abcdef\0";
	int result = htoi(s);
	char s_1[] = "0Xff01";
	int result_1 = htoi(s_1);
	printf("Result %d from: %s\n", result, s);
	printf("Result %d from: %s\n", result_1, s_1);
}
