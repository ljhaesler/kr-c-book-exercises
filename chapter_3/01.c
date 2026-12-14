/*
 * exercise 3-1
 * `binsearch` makes two tests inside the while loop
 * when one would suffice (given more tests outside).
 * write a version with only one test inside the loop,
 * and measure the difference at run-time.
*/

/*
 * binsearch: find x in {v[0] <= v[1] <= ... <= v[n-1]}
 * int binsearch(int x, int v[], int n)
 * {
 *	int low, high, mid;
 *
 *	low = 0;
 *	high = n-1;
 *	while (low <= high) {
 *		mid = (low+high)/2;
 *		if (x < v[mid])
 *			high = mid+1;
 *		else if (x > v[mid])
 *			low = mid+1;
 *		else
 *			return mid;
 *	}
 *	return -1;
 * }
*/

#import <stdio.h>

int binsearch(int x, int v[], int n)
{
	int low, high, mid;

	low = 0;
	high = n-1;

	while (low < high) {
		/*
		 * we have to remove `low <= high` here:
		 * if `low == high`, then mid == low == high
		 * and if `v[mid] == x`
		 * then the `high = mid` branch will always run, and the while
		 * will never quit
		*/
		mid = (low+high)/2;
		/*
		 * the main thing to bear in mind here is that mid is necessarily
		 * rounded down to an int value. this means if
		 * `high == low + 1` then `mid == low`
		*/

		if (x > v[mid])
			low = mid+1;
		else
			high = mid;
		/*
		 * note the use of `high = mid` here:
		 * if, for this loop, x == v[mid], then high = mid will
		 * not exclude this value for mid.
		 * this continues until `low >= high`
		*/
	}

	mid = (low+high)/2;
	// we need to calculate `mid` one last time outside the loop

	if (v[mid] == x) return mid;
	else return -1;
}

int main()
{
	int x = 33;
	int n = 5;
	int v[n];

	v[0] = 9;
	v[1] = 11;
	v[2] = 26;
	v[3] = 33;
	v[4] = 55;

	int res = binsearch(x, v, n);

	if (res == -1) printf("Value %d not present inside array\n", x);
	else printf("Value %d at index %d\n", x, res);
}
