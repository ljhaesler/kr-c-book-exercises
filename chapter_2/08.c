/*
 * exercise 2-8
 * write a function `rightrot(x,n)` that returns the value
 * of the int `x` rotated to the right by `n` positions
*/

#import <stdio.h>

unsigned rightrot(unsigned x, int n)
{
	/*
	 * let's consider a rightrot of 11 places
	 * x = 1110 1010 1100 1011
	 * n = 11
	 *
	 *                 n
	 *                 v
	 * x = 1110 1010 1100 1011
	 * where the expected final result is
	 * x = 0101 1001 0111 1101
	 *
	 * a simpler place to start would be a rightrot of 1 place
	 * x = 1111 1111 0000 0000
	 * n = 1
	 *
	 * return = 0111 1111 1000 0000
	 *
	 * it might be possible to store the value of `x`
	 * after its been right-shifted by `n`
	 * and then, using a mask, insert the values of `x`
	 * that were zeroed out into that stored value.
	 *
	 * for example:
	 * x = 0111 0111 0100 0100
	 * n = 5
	 * mask = 0000 0000 0001 1111
	 * x >> n = 0000 0011 1011 1010
	 * x & mask = 0000 0000 0000 0100
	 * then in order to shift the mask bits into position
	 * we need the word length of an unsigned int
	 * (it turns out this is necessary to complete the exercise)
	 *
	 * for a word size of 32-bits, we'd expect:
	 * (x & mask) << (32 - n)
	*/

	int size = 0;
	int word = 1;

	while (word != 0) {
		size++;
		word = word << 1;
	}

	unsigned mask = ~(~0 << n);

	return (x >> n) | ((x & mask) << (size - n));
}

int main()
{
	unsigned test = rightrot(2048, 4);

	printf("result: %u\n", test);
}
