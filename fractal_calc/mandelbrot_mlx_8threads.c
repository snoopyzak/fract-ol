#include <mlx.h>
#include <math.h>
#include <stdio.h>
#include <complex.h>
#include <stdlib.h>
#include <pthread.h>

#define WIDTH 800
#define HEIGHT 600
#define MAX_ITER 500
#define THREADS 8 // Number of threads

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

typedef struct s_thread_data {
    t_mlx *mlx;
    int start_y;
    int end_y;
} t_thread_data;

int mandelbrot(double real, double imag) {
    complex double c = real + imag * I;
    complex double z = 0;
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

void *draw_mandelbrot_thread(void *arg) {
    t_thread_data *data = (t_thread_data *)arg;
    t_mlx *mlx = data->mlx;

    for (int y = data->start_y; y < data->end_y; y++) {
        for (int x = 0; x < WIDTH; x++) {
            double real = (x - WIDTH / 2) * mlx->zoom + mlx->x_offset;
            double imag = (y - HEIGHT / 2) * mlx->zoom + mlx->y_offset;
            int iter = mandelbrot(real, imag);

            int color = (iter == MAX_ITER) ? 0x000000 : (iter * 0xFFFFFF / MAX_ITER);
            put_pixel(mlx, x, y, color);
        }
    }
    return NULL;
}

void draw_mandelbrot(t_mlx *mlx) {
    pthread_t threads[THREADS];
    t_thread_data thread_data[THREADS];
    int step = HEIGHT / THREADS;

    for (int i = 0; i < THREADS; i++) {
        thread_data[i].mlx = mlx;
        thread_data[i].start_y = i * step;
        thread_data[i].end_y = (i + 1) * step;
        pthread_create(&threads[i], NULL, draw_mandelbrot_thread, &thread_data[i]);
    }

    for (int i = 0; i < THREADS; i++)
        pthread_join(threads[i], NULL);

    mlx_put_image_to_window(mlx->mlx, mlx->win, mlx->img, 0, 0);
}

int key_hook(int keycode, t_mlx *mlx) {
    if (keycode == 65307)
        exit(0);
    else if (keycode == 65361) mlx->x_offset -= mlx->zoom * 50;
    else if (keycode == 65363) mlx->x_offset += mlx->zoom * 50;
    else if (keycode == 65362) mlx->y_offset -= mlx->zoom * 50;
    else if (keycode == 65364) mlx->y_offset += mlx->zoom * 50;
    draw_mandelbrot(mlx);
    return (0);
}

int mouse_hook(int button, int x, int y, t_mlx *mlx) {
    if (button == 4) { 
        mlx->zoom *= 0.8;
        mlx->x_offset += ((x - WIDTH / 2) * mlx->zoom) * 0.2;
        mlx->y_offset += ((y - HEIGHT / 2) * mlx->zoom) * 0.2;
    }
    if (button == 5) { 
        mlx->zoom /= 0.8;
        mlx->x_offset -= ((x - WIDTH / 2) * mlx->zoom) * 0.2;
        mlx->y_offset -= ((y - HEIGHT / 2) * mlx->zoom) * 0.2;
    }
    draw_mandelbrot(mlx);
    return (0);
}

int main() {
    t_mlx mlx;

    mlx.mlx = mlx_init();
    mlx.win = mlx_new_window(mlx.mlx, WIDTH, HEIGHT, "Mandelbrot (Fast)");
    mlx.img = mlx_new_image(mlx.mlx, WIDTH, HEIGHT);
    mlx.addr = mlx_get_data_addr(mlx.img, &mlx.bpp, &mlx.line_len, &mlx.endian);
    mlx.zoom = 3.0 / WIDTH;
    mlx.x_offset = -2.0;
    mlx.y_offset = -1.0;

    draw_mandelbrot(&mlx);
    mlx_key_hook(mlx.win, key_hook, &mlx);
    mlx_mouse_hook(mlx.win, mouse_hook, &mlx);
    mlx_loop(mlx.mlx);
    return (0);
}
