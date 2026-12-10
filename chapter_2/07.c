/*
 * exercise 2-7
 * write a function `invert(x,p,n)` that returns `x` with
 * the `n` bits that begin at position `p` inverted.
*/

/*
 * this is a somewhat simpler version of the previous exercise.
 * if we take
 * x = 1110 1001 1111 0101
 * p = 7
 * n = 3
 *
 *               p  n
 *               v  v
 * x = 1110 1001 1111 0101
 * where the final expected result is
 * x = 1110 1001 0001 0101
*/

unsigned invert(unsigned x, int p, int n)
{
	// we can use the mask logic from the previous exercise
	unsigned mask = ~(~0 << n) << (p+1-n);

	/*
	 * `mask & x` gives us the bits we'll need to flip
	 * with zeroes everywhere else.
	 * 
	 * `~(mask & x)` inverts those bits, but flips the rest of
	 * the zeroes as well, so we use `& mask` again
	 *
	 * finally, `~mask & x` will zero-out the bits we need to flip
	 * and we can OR these two values together.
	*/
	return ~(mask & x) & mask | (~mask & x);

	/*
	 * notably, C provides an XOR operation: ^
	 * as a reminder, if two inputs are the same, XOR returns 0
	 * because we mask 1 in the places we need to flip, running
	 * `x^mask` will simply flip (1,1) to 0, and (0,1) to 1.
	 *
	 * this means that all we would really need to do is:
	 * `return x ^ mask;`
	*/
}

int main()
{
	return 0;
}


