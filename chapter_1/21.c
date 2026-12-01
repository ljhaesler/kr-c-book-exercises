/*
 * exercise 1-21
 * write a program `entab` that replaces strings of blanks
 * by the minimum number of tabs and blanks to achieve
 * the same spacing.
*/

#define TABSTOP 6

#import <stdio.h>

/*
 * i'm going to write this program using putchar
 * which will fix the issues associated with overflowing strings
 *
 * this is actually quite a complicated exercise:
 * tabstops are annoying to wrap your head around
 * and visually comparing the output of two files isn't really possible
 *
 * the idea here is that blanks shouldn't be printed immediately:
 * we need to count them until we know whether or not there are enough of
 * them to insert a '\t' in their place or not
 *
 * essentially, the logic of main() is as follows:
 * -> start counting characters from stdin via getchar()
 * -> we want to count and see if any ' ' chars occur consecutively
 *    therefore, we increment `++blanks` whenever we see one
 * -> if this is the first ' ' char in a (potential) series, we want to know how
 *    many `blanks` we will need to reach a stop: `blanks_to_stop`
 * -> if the number of consecutive `blanks` is equal to how many we need
 *    then we `putchar()` a '\t', OR a ' ' if `blanks == 1`.
 *    Now we can reset the `blanks` counter.
 * -> if the char is not a ' ', then we can `putchar()` all the stored `blanks`
 *    and then `putchar()` the char that isn't a ' '
 * -> finally, we need to increment the `line_position`, which keeps track of
 *    the column we're currently at. In this program, every 6 columns is a
 *    TABSTOP, and each character takes up one space in the column.
 *    (except the '\t' character)
 *
 * That's the basic logic
 * but there are some additional conditions to look out for:
 * -> if the char is a '\n', we want to reset the line_position
 *    otherwise, on the next line, our tabs will be misaligned
 * -> if the char is a '\t', we need to move the line_position to the position 
 *    it *should* be after a tab: a '\t' is not (always) a single column.
 *    otherwise, again, our tabs will get misaligned.
*/
int main()
{
	int c;
	int blanks = 0;
	int line_position = 0;
	int blanks_to_stop = 0;

	while ((c = getchar()) != EOF) {
		if (c == ' ') {
			++blanks;
			if (blanks == 1)
				blanks_to_stop = TABSTOP - (line_position % TABSTOP);

			if (blanks == blanks_to_stop) {
				if (blanks == 1)
					putchar(' ');
				else
					putchar('\t');
				blanks = 0;
			}
		} else {
			for (int i = blanks; i > 0; --i)
				putchar(' ');
			blanks = 0;
			putchar(c);
		}
		
		if (c == '\n') {
			line_position = 0;
		} else if (c == '\t') {
			line_position += TABSTOP - (line_position % TABSTOP);
		} else ++line_position;
	}
}
