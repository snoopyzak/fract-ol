#include <stdio.h>
#include <complex.h>
#include <math.h>

#define MAX_ITER 1000
#define THRESHOLD 2.0

int mandelbrot(complex double c) {
	complex double z = 0 + 0*I;
	int iter;
	for (iter = 0; iter < MAX_ITER; iter++) {
		z = z*z + c;
		if (cabs(z) > THRESHOLD) {
			return iter;
		}
	}
	return iter;
}

int main() {
    double real_start = -1.0, real_end = 0.5;
    double imag_start = -1.0, imag_end = 1.0;
    double step = 0.005;
    int mandelbrot_count = 0;  // Count numbers in the Mandelbrot set

    for (double real = real_start; real <= real_end; real += step) {
        for (double imag = imag_start; imag <= imag_end; imag += step) {
            complex double c = real + imag*I;
            int result = mandelbrot(c);
            if (result == MAX_ITER) {
                mandelbrot_count++;
                printf("(%f, %f) is in the Mandelbrot set.\n", real, imag);
            }
        }
    }

    printf("\nTotal Mandelbrot numbers found: %d\n", mandelbrot_count);
    return 0;
}

