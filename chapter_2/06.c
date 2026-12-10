/*
 * exercise 2-6
 * write a function `setbits(x,p,y,n)` that returns `x` with
 * the `n` bits that begin at position `p` set to the rightmost
 * `n` bits of `y`, leaving the other bits unchanged
*/

/*
 * what this exercise is for asking is best illustrated by an example:
 * if we take
 * x = 1011 0011 1011 1111
 * p = 5
 * n = 2
 * y = 1111 0011 0111 1000
 *
 *                 p   n
 *                 v   v
 * x = 1011 0011 1011 1111
 * y = 1111 0011 0111 1001 <- the `n` rightmost bits are `01`
 *
 * therefore, the final expected result is:
 * x = 1011 0011 1001 1111
 *
 * this also means that the function always expects p > n
*/

unsigned setbits(unsigned x, int p, int n, unsigned y)
{
	/*
	 * We can start by obtaining the rightmost `n` bits of `y`
	 * the statement `y & ~(~0 << n)` will zero out every bit
	 * inside `y` except for the last `n` bits
	 *
	 * we can consider ~0 as an entire word of 1-bits, which we
	 * then left-shift by `n`, which inserts `n` 0-bits on the
	 * right of our word. Then we invert this word, giving us
	 * 0-bits, and `n` 1-bits on the right side.
	 *
	 * finally, when we AND this word with y, we zero out all
	 * the bits of `y`, expect the last `n` bits.
	 *
	 * Now we need to insert these `n` bits inside of `x`, starting
	 * at position `p`
	 *
	 * let's take a look at the current state:
	 * x = 1011 0011 1011 1111
	 * y = 1111 0011 0111 1001
	 * p = 5
	 * n = 2
	 *
	 * y & ~(~0 << n)) = 0000 0000 0000 0001
	 *
	 * if we left shift this value by `p+1 - n`, and OR the
	 * last `p+1 - n` bits of `x` into this value, we get:
	 * ((x & ~(~0 << (p+1 - n)) | ((y & ~(~0 << n)) << (p+1 - n)))
	 *
	 * the result of this being:
	 * => 0000 0000 0000 1111 | 0000 0000 0000 0001 << 4
	 * => 0000 0000 0000 1111 | 0000 0000 0001 0000
	 *  = 0000 0000 0001 1111
	 *
	 * Now that we have this value, we just need the first bits of `x`
	 * until position `p`. the index of `p` starts at the last bit of `x`
	 * and we don't necessarily know the length of the word in advance.
	 * We can still zero-out the last `p + 1` bits of `x` however:
	 * `x & (~0 << p + 1)`
	 * Which equates to:
	 * => 1011 0011 1011 1111 & 1111 1111 1100 0000
	 *  = 1011 0011 1000 0000
	 *
	 * which we can finally OR with our previous value:
	 * => 0000 0000 0001 1111 | 1011 0011 1000 0000
	 *  = 1011 0011 1001 1111
	 *
	 * this leaves us with the very long final expression:
	 *    x & ~(~0 << (p+1 - n))
	 * OR (y & ~(~0 << n)) << (p+1-n)
	 * OR x & (~0 << p+1)
	*/

	return ((x & ~(~0 << (p+1-n))) | ((y & ~(~0 << n)) << (p+1-n))) | (x & (~0 << (p+1)));
}

unsigned simpler_setbits(unsigned x, int p, int n, unsigned y)
{
	/*
	 * So a simpler way of conceptualizing this problem is by
	 * constructing a bitmask. Essentially, this is just a word
	 * where all the bits are 0, except `n` bits, starting from `p`
	 *
	 * if p = 8, and n = 5, then mask = 0000 0001 1111 0000
	 *
	 * with this mask, we can zero-out the bits inside `x` we need
	 * to replace with the bits from `y`:
	 * ~mask & x = xxxx xxx0 0000 xxxx
	 *
	 * and then we can left-shift y by `p+1-n`, and zero-out all the bits
	 * that aren't the `n` bits:
	 * mask & (y << p+1-n) = 0000 000y yyyy 0000
	 *
	 * then we just need to OR them together:
	 * xxxx xxx0 0000 xxxx | 0000 000y yyyy 0000
	 * xxxx xxxy yyyy xxxx
	*/

	unsigned mask = ~(~0 << n) << (p+1-n);

	return (~mask & x) | (mask & (y << (p+1-n)));
}
int main()
{
	return 0;
}
