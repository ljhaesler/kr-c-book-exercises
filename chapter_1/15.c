/*
 * exercise 1-15
 * rewrite the temperature conversion program
 * from exercise 1-3 to use a function for conversion
*/

#include <stdio.h>

/* functions are expected to be declared before they're called
 * C99 onwards removed implicit function declaration
 * so in the book it's not an issue, here it is
*/

int f_to_c(int fahr) {
	return 5 * (fahr-32) / 9;
}

int c_to_f(int celsius) {
	return (celsius * 9/5) + 32;
}

int main() {
	int fahr, celsius;
	int lower, upper, step;

	lower = 0;
	upper = 300;
	step = 20;

	fahr = lower;

	printf("Fahrenheit\tCelsius\n");
	while (fahr <= upper) {
		celsius = f_to_c(fahr);
		printf("%d\t\t%d\n", fahr, celsius);
		fahr = fahr + step;
	}
}

