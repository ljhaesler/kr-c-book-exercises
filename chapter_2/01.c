/*
 * exercise 2-1
 * write a program to determine the ranges of
 * char, short, int, long, float, both unsigned and signed
*/
#import <stdio.h>
#import <math.h>

int main()
{
	char standard_char = 1;
	char prev_char = 0;
	while (1) {
		/*
		 * the standard_char == (standard_char << 1) + 1 expression
		 * relies on undefined behaviour. When standard_char = -1
		 * and we perform standard_char << 1, we expect -2 (11111110)
		 * but left-shifting a negative number is undefined in C.
		 *
		 * Also, this expression undergoes integer promotion,
		 * and it's essentially just luck that the expression ever
		 * returns true.
		 *
		 * Essentially, standard_char is implicitly converted to an int
		 * and then the bitwise operations are performed on it.
		 * when standard_char hits 127, (127 >> 1) + 1 = 255
		 * this 255 is an int value, and doesn't fit inside a signed char
		 *
		 * the compiler knows that 0x000000FF is a 32-bit int value that fits
		 * inside of a single char.
		 * so the compiler simply inserts 0xFF into the standard_char.
		 * which means we have standard_char = -1.
		 *
		 * Then we hit our expression: `standard_char == (standard_char << 1) + 1`
		 * and our char value of `-1` is converted to an int value of `-1`
		 * importantly, an int value of `-1` is actually `0xFFFFFFFF`
		 * Logically, our `char -1` of `0xFF` and our `int -1` of `0xFFFFFFFF`
		 * are nowhere near the same on the bit level.
		 *
		 * So, by luck, everything here is handled 'gracefully' by the compiler
		 * `(0xFFFFFFFF << 1) + 1 = 0x1FFFFFFFE + 1 = 0x1FFFFFFFF`
		 * Which, re-inserted into a 32-bit int is just
		 * `0xFFFFFFFF`
		 * Therefore, 0xFFFFFFFF == 0xFFFFFFFF
		 *
		 * This is only a problem when we try to apply this same logic
		 * to unsigned values instead. Say we have an unsigned char:
		 * unsigned char = 255 = 0xFF
		 * If we use our expression: `unsigned_char == (unsigned_char << 1) + 1`
		 * then our u_char 255 is converted to an int 255
		 * u_char 255 = 0xFF, int 255 = 0x000000FF
		 * So, when we bit-shift:
		 * `(0x000000FF << 1) + 1 = 0x000001FE + 1 = 0x000001FF = 511`
		 * in this case, 255 != 511, and the while loop continues
		 *
		 * Additionally, on MacOS, char is signed by default, but on
		 * other systems, char may be unsigned by default.
		*/
		if (standard_char == (standard_char << 1) + 1) {
			printf("Max positive signed standard char: %d\n", prev_char);
			printf("Max negative signed standard char: %d\n", standard_char);
			printf("-1 expected for two's complement\n");
			prev_char += 1;
			printf("Min negative signed standard char: %d\n", prev_char);
			break;
		} else {
			prev_char = standard_char;
			standard_char = (standard_char << 1) + 1;
		}
	}

	printf("------------------\n");

	unsigned char unsigned_char = 1;
	while (1) {
		if (unsigned_char == (unsigned char)(unsigned_char << 1) + 1) {
			printf("Max unsigned standard char: %d\n", unsigned_char);
			break;
		} else {
			unsigned_char = (unsigned_char << 1) + 1;
		}
	}

	printf("------------------\n");

	int standard_int = 1;
	int prev_int = 0;
	while (1) {
		/*
		 * here we can rely on the same logic as for standard_char
		 * overflow to -1 means our expression holds true
		*/
		if (standard_int == (standard_int << 1) + 1) {
			printf("Max positive signed standard int: %d\n", prev_int);
			printf("Max negative signed standard int: %d\n", standard_int);
			printf("-1 expected for two's complement\n");
			prev_int += 1;
			printf("Min negative signed standard int: %d\n", prev_int);
			break;
		} else {
			prev_int = standard_int;
			standard_int = (standard_int << 1) + 1;
		}
	}

	printf("------------------\n");


	unsigned int unsigned_int = 1;
	while (1) {
		if (unsigned_int == (unsigned_int << 1) + 1) {
			// just need to remember to print `%u` and not `%d` for u_int
			printf("Max unsigned standard int: %u\n", unsigned_int);
			break;
		} else {
			unsigned_int = (unsigned_int << 1) + 1;
		}
	}

	printf("------------------\n");

	short short_int = 1;
	short prev_short_int = 0;
	while (1) {
		if (short_int == (short_int << 1) + 1) {
			printf("Max positive signed short int: %d\n", prev_short_int);
			printf("Max negative signed short int: %d\n", short_int);
			printf("-1 expected for two's complement\n");
			prev_short_int += 1;
			printf("Min negative signed short int: %d\n", prev_short_int);
			break;
		} else {
			prev_short_int = short_int;
			short_int = (short_int << 1) + 1;
		}
	}

	printf("------------------\n");

	unsigned short unsigned_short_int = 1;
	while (1) {
		/*
		 * here we run into the same issue as with unsigned_char
		 * a short is converted to an int for this expression
		 * therefore, we have to enforce the conversion
		*/
		if (unsigned_short_int == (unsigned short)(unsigned_short_int << 1) + 1) {
			printf("Max unsigned short int: %u\n", unsigned_short_int);
			break;
		} else {
			unsigned_short_int = (unsigned_short_int << 1) + 1;
		}
	}

	printf("------------------\n");

	long long_int = 1;
	long prev_long_int = 0;
	while (1) {
		if (long_int == (long_int << 1) + 1) {
			printf("Max positive signed long int: %ld\n", prev_long_int);
			printf("Max negative signed long int: %ld\n", long_int);
			printf("-1 expected for two's complement\n");
			prev_long_int += 1;
			printf("Min negative signed long int: %ld\n", prev_long_int);
			break;
		} else {
			prev_long_int = long_int;
			long_int = (long_int << 1) + 1;
		}
	}

	printf("------------------\n");

	unsigned long unsigned_long_int = 1;
	while (1) {
		if (unsigned_long_int == (unsigned_long_int << 1) + 1) {
			// `%lu` rather than `%ld` for unsigned
			printf("Max unsigned long int: %lu\n", unsigned_long_int);
			break;
		} else {
			unsigned_long_int = (unsigned_long_int << 1) + 1;
		}
	}

	printf("------------------\n");

	/*
	 * floats are stored in a rather unique way
	 * notably, they are always signed, with no way to make them unsigned
	 *
	 * for a 32-bit float, we can assign the bits:
	 *  sign | exponent (8 bits) | fraction (23 bits)
	 *    s  |     eeeeeeee      | fffffffffffffffffffffff
	 *
	 * - a sign of 0 is a positive number, 1 is negative
	 * - the exponent value is a power of two, and is biased by -127
	 *   for example:
	 *   if we have exponent bits `00000001 = 1`, we get an exponent of 2^(-126)
	 *   exponent bits `11111110 = 254` give an exponent of 2^(127)
	 *   and exponent bits `01111111 = 127` give an exponent of 2^(0)
	 * - the fraction is a binary fraction. To convert, we can take the decimal
	 *   value represented by these bits, and divide it by 2^23
	 *
	 * So, the following value in binary, if we consider it as a float:
	 * `01101100 01111111 11110111 01101111 = 0x6C7FF76F`
	 * -> a positive number, with an exponent of 2^89
	 *    and a fraction equal to 8386415 / 2^23
	 * -> 1.99973857 * 2^89 = 1.2378 * 10^27 (1.2378e+27)
	 *
	 * as it stands, this loop doesn't print the largest float value
	 * it only finds the float with the largest exponent value.
	 * in order to find the real max float, we have to find a way of
	 * filling in the fraction bits as well.
	 *
	 * Filling in the fraction bits via decimal values basically involves
	 * calculating 0.99999... until the 23-bit value can no longer hold
	 * any more precision
	 *
	 * The main feature of a binary fraction is that the leftmost bit
	 * always represents a decimal fraction of 0.5:
	 * (1*2^(n-1)) / 2*n = 0.5
	 * This continues in precision for each extra bit that the binary
	 * fraction is given in order to encode its value.
	 * Essentially, for our 23-bit value, each subsequent bit encodes
	 * half the decimal fraction of the previous one:
	 * -> 23rd = (1*2^22) / 2*23 = 0.5
	 *    22nd = (1*2^21) / 2*23 = 0.25
	 *    21st = (1*2^20) / 2*23 = 0.125
	 *    etc...
	 *
	 * When summed together, and given enough precision, these bits can encode
	 * pretty much all fractional decimal values between 0 and 1.
	 * So filling in a 23-bit fraction value is a question of adding
	 * 0.5, 0.25, 0.125, etc..., until it overflows.
	 *
	 * However, our float value operates differently, because it also encodes
	 * an exponent value. Let's say we have an exponent value of 132. If we consider
	 * that our fraction bits are empty, we get:
	 * 1.0 * 2^5 = 32
	 * In order to raise the value of our leftmost bit to 1, we'd want:
	 * 1.5 * 2^5 = 48
	 * And if we wanted our two leftmost bits raised to 1, we'd want:
	 * 1.75 * 2^5 = 56
	 * etc...
	 *
	 * This pattern applies to all positive exponent values.
	 * If we want to find the smallest float value, then we wouldn't
	 * want to raise our fraction bits anyway.
	 *
	*/

	float standard_float = 1;
	float prev_standard_float = 0;
	while (1) {
		if (standard_float == standard_float * 2) {
			printf("Max exponent float: %e\n", prev_standard_float);
			break;
		} else {
			prev_standard_float = standard_float;
			standard_float = standard_float * 2;
		}
	}

	float h = standard_float = prev_standard_float;

	while(1) {
		if (standard_float == standard_float + (h / 2)) {
			printf("Max float: %e\n", prev_standard_float);
			break;
		} else {
			prev_standard_float = standard_float;
			standard_float = standard_float + (h / 2);
			h = h / 2;
		}
	}

	standard_float = 1;
	prev_standard_float = 0;
	while (1) {
		if (standard_float == standard_float / 2) {
			printf("Min float: %e\n", prev_standard_float);
			break;
		} else {
			prev_standard_float = standard_float;
			standard_float = standard_float / 2;
		}
	}

	printf("------------------\n");

	/* 
	 * unless a suffix is present, a constant with a decimal point is
	 * interpreted as a double
	*/
	double standard_double = 1.0;
	double prev_standard_double = 0.0;
	while (1) {
		if (standard_double == standard_double * 2.0) {
			printf("Max exponent double: %e\n", prev_standard_double);
			break;
		} else {
			prev_standard_double = standard_double;
			standard_double = standard_double * 2.0;
		}
	}

	double d = standard_double = prev_standard_double;

	while(1) {
		if (standard_double == standard_double + (d / 2)) {
			printf("Max double: %e\n", prev_standard_double);
			break;
		} else {
			prev_standard_double = standard_double;
			standard_double = standard_double + (d / 2);
			d = d / 2;
		}
	}

	standard_double = 1.0;
	prev_standard_double = 0.0;
	while (1) {
		if (standard_double == standard_double / 2.0) {
			printf("Min double: %e\n", prev_standard_double);
			break;
		} else {
			prev_standard_double = standard_double;
			standard_double = standard_double / 2.0;
		}
	}

	printf("------------------\n");

	long double long_double = 1.0;
	long double prev_long_double = 0.0;
	while (1) {
		if (long_double == long_double * 2.0) {
			printf("Max long double: %Le\n", prev_long_double);
			break;
		} else {
			prev_long_double = long_double;
			long_double = long_double * 2.0;
		}
	}

	long double l_d = long_double = prev_long_double;

	while(1) {
		if (long_double == long_double + (l_d / 2)) {
			printf("Max double: %Le\n", prev_long_double);
			break;
		} else {
			prev_long_double = long_double;
			long_double = long_double + (l_d / 2);
			l_d = l_d / 2;
		}
	}

	long_double = 1.0;
	prev_long_double = 0.0;
	while (1) {
		if (long_double == long_double / 2.0) {
			printf("Min long double: %Le\n", prev_long_double);
			break;
		} else {
			prev_long_double = long_double;
			long_double = long_double / 2.0;
		}
	}

	printf("`long double` and `double` are expected to be the same on Apple Silicon\n");
}
