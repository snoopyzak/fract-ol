#include <stdio.h>
#include <complex.h>

#define WIDTH 800      // Image width
#define HEIGHT 800     // Image height
#define MAX_ITER 1000  // Iteration depth for Mandelbrot calculation
#define THRESHOLD 2.0  // Escape condition

// Function to check if a point is in the Mandelbrot set
int mandelbrot(complex double c) {
    complex double z = 0 + 0*I;
    int iter;
    for (iter = 0; iter < MAX_ITER; iter++) {
        z = z*z + c;
        if (cabs(z) > THRESHOLD) {
            return iter;  // Returns how quickly it escaped
        }
    }
    return MAX_ITER;  // Means it did NOT escape
}

int main() {
    FILE *image = fopen("mandelbrot.ppm", "w");  // Open file
    fprintf(image, "P3\n%d %d\n255\n", WIDTH, HEIGHT);  // PPM Header

    double real_start = -2.0, real_end = 1.0;
    double imag_start = -1.5, imag_end = 1.5;

    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            double real = real_start + (real_end - real_start) * x / WIDTH;
            double imag = imag_start + (imag_end - imag_start) * y / HEIGHT;
            complex double c = real + imag * I;

            int iter = mandelbrot(c);
            
            // Color: Black for Mandelbrot set, grayscale otherwise
            int color = (iter == MAX_ITER) ? 0 : (255 * iter / MAX_ITER);
            fprintf(image, "%d %d %d ", color, color, color);  // Grayscale output
        }
        fprintf(image, "\n");
    }

    fclose(image);
    printf("Image generated: mandelbrot.ppm\n");
    return 0;
}

