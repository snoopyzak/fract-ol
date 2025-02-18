#include <stdio.h>
#include <complex.h>

#define WIDTH 1920       // High resolution width
#define HEIGHT 1080      // High resolution height
#define MAX_ITER 1000    // Increase iteration depth
#define THRESHOLD 2.0    // Escape condition

// Mandelbrot function
int mandelbrot(complex double c) {
    complex double z = 0 + 0*I;
    int iter;
    for (iter = 0; iter < MAX_ITER; iter++) {
        z = z*z + c;
        if (cabs(z) > THRESHOLD) {
            return iter;  // Return escape time
        }
    }
    return MAX_ITER;  // Remains in the set
}

int main() {
    FILE *image = fopen("mandelbrot.ppm", "w");
    fprintf(image, "P3\n%d %d\n255\n", WIDTH, HEIGHT);  // PPM header

    // Zoom into a more detailed area (main Mandelbrot shape)
    double real_start = -2.0, real_end = 1.0;
    double imag_start = -1.2, imag_end = 1.2;

    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            double real = real_start + (real_end - real_start) * x / WIDTH;
            double imag = imag_start + (imag_end - imag_start) * y / HEIGHT;
            complex double c = real + imag * I;

            int iter = mandelbrot(c);
            
            // Use a **color gradient** instead of grayscale
            int r, g, b;
            if (iter == MAX_ITER) {
                r = g = b = 0;  // Mandelbrot set (black)
            } else {
                double t = (double)iter / MAX_ITER;
                r = (int)(9 * (1 - t) * t * t * t * 255);
                g = (int)(15 * (1 - t) * (1 - t) * t * t * 255);
                b = (int)(8.5 * (1 - t) * (1 - t) * (1 - t) * t * 255);
            }

            fprintf(image, "%d %d %d ", r, g, b);
        }
        fprintf(image, "\n");
    }

    fclose(image);
    printf("Image generated: mandelbrot.ppm\n");
    return 0;
}

