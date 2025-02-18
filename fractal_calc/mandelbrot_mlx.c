#include <mlx.h>
#include <math.h>
#include <stdio.h>
#include <complex.h>
#include <stdlib.h>

#define WIDTH 800
#define HEIGHT 600
#define MAX_ITER 1000

typedef struct s_mlx {
    void    *mlx;
    void    *win;
    void    *img;
    char    *addr;
    int     bpp;
    int     line_len;
    int     endian;
    double  zoom;
    double  x_offset;
    double  y_offset;
} t_mlx;

int mandelbrot(double real, double imag) {
    complex double c = real + imag * I;
    complex double z = 0 + 0 * I;
    int iter = 0;

    while (cabs(z) <= 2.0 && iter < MAX_ITER) {
        z = z * z + c;
        iter++;
    }
    return iter;
}

void put_pixel(t_mlx *mlx, int x, int y, int color) {
    if (x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT) {
        char *dst = mlx->addr + (y * mlx->line_len + x * (mlx->bpp / 8));
        *(unsigned int *)dst = color;
    }
}

void draw_mandelbrot(t_mlx *mlx) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            double real = ((x - WIDTH / 2) * mlx->zoom) + mlx->x_offset;
            double imag = ((y - HEIGHT / 2) * mlx->zoom) + mlx->y_offset;
            int iter = mandelbrot(real, imag);

            int color = iter == MAX_ITER ? 0x000000 : (iter * 255 / MAX_ITER) << 16;
            put_pixel(mlx, x, y, color);
        }
    }
    mlx_put_image_to_window(mlx->mlx, mlx->win, mlx->img, 0, 0);
}

int key_hook(int keycode, t_mlx *mlx) {
    if (keycode == 65307)  // Escape key to exit
        exit(0);
    else if (keycode == 65361) mlx->x_offset -= mlx->zoom * 40; // Left arrow
    else if (keycode == 65363) mlx->x_offset += mlx->zoom * 40; // Right arrow
    else if (keycode == 65362) mlx->y_offset -= mlx->zoom * 40; // Up arrow
    else if (keycode == 65364) mlx->y_offset += mlx->zoom * 40; // Down arrow
    draw_mandelbrot(mlx);
    return (0);
}

int mouse_hook(int button, int x, int y, t_mlx *mlx) {
    if (button == 4) { // Zoom in
        mlx->zoom *= 0.9;
        mlx->x_offset += ((x - WIDTH / 2) * mlx->zoom) * 0.1;
        mlx->y_offset += ((y - HEIGHT / 2) * mlx->zoom) * 0.1;
    }
    if (button == 5) { // Zoom out
        mlx->zoom /= 0.9;
        mlx->x_offset -= ((x - WIDTH / 2) * mlx->zoom) * 0.1;
        mlx->y_offset -= ((y - HEIGHT / 2) * mlx->zoom) * 0.1;
    }
    draw_mandelbrot(mlx);
    return (0);
}

int main() {
    t_mlx mlx;

    mlx.mlx = mlx_init();
    mlx.win = mlx_new_window(mlx.mlx, WIDTH, HEIGHT, "Mandelbrot");
    mlx.img = mlx_new_image(mlx.mlx, WIDTH, HEIGHT);
    mlx.addr = mlx_get_data_addr(mlx.img, &mlx.bpp, &mlx.line_len, &mlx.endian);
    mlx.zoom = 4.0 / WIDTH;
    mlx.x_offset = -2.0;
    mlx.y_offset = -1.5;

    draw_mandelbrot(&mlx);
    mlx_key_hook(mlx.win, key_hook, &mlx);
    mlx_mouse_hook(mlx.win, mouse_hook, &mlx);
    mlx_loop(mlx.mlx);
    return (0);
}

