/*
 * exercise 2-9
 * in a two's complement number system
 * `x &= (x-1)` deletes the rightmost 1-bit in `x`
 * Use this observation to write a faster version of `bitcount`
*/

/*
 * bitcount: count 1-bits in x
 *
 * int bitcount(unsigned x)
 * {
 * 	int b;
 *
 * 	for (b=0; x!=0; x>>=1)
 * 		if (x&01)
 * 			b++;
 *
 * 	return b;
 * }
*/

/*
 * x &= (x-1)
 * in a two's complement number system, dependent on word-size:
 * -1 = ~0 (all 1-bits)
 * and subtraction in a two's complement system is performed by
 * inverting the subtractor, and summing instead:
 * x-1 = x+(-1)
 *
 * therefore, if x = 100
 * 0110 0100 &= (0110 0100 + 1111 1111)
 *
 *   01100100
 * + 11111111
 * ----------
 *(1)01100011
 *
 * => 0110 0100 & 0110 0011 = 0110 0000
 *
 * Essentially, subtraction in a two's complement number system
 * has the effect of flipping all bits, from left to right,
 * starting from the rightmost 1-bit
 *
 * flipping these bits, and then AND-ing them with the initial
 * value, will simply zero them out. Therefore, the rightmost
 * 1-bit is deleted.
 *
 * more examples:
 * 0111 1111 &= (0111 1111 + 1111 1111)
 * => (1) 0111 1110 &= 0111 1111 = 0111 1110
 *
 * 0111 1101 + 1111 1111 = (1) 0111 1100
 * 0111 1100 &= 0111 1101 = 0111 1100
 *
 * bitcount can take advantage of this. eventually, if we keep
 * deleting the rightmost bits, we'll be left with 0.
*/

#import <stdio.h>

int bitcount(unsigned x)
{
	int b = 0;

	while (x != 0) {
		b++;
		x &= (x-1);
	}

	return b;
}

int main()
{
	int x = 123; // 123 = 0111 1011 (six 1-bits)
	int b = bitcount(x);

	printf("Number of 1-bits in %d: %d\n", x, b);
}

