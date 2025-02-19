#include "fractol.h"

static void	my_pixel_put(int x, int y, int color, t_img *img)
{
	int	offset;

	offset = (y * img->line_len + x * (img->bits_pp / 8));
	*(unsigned int *)(img->pixels_ptr + offset) = color;
}

static void	handle_pixels(int x, int y, t_fractol *fractol)
{
	t_complex	z;
	t_complex	c;
	int			iter;
	int			color;

	z.real = 0.0;
	z.imaginary = 0.0;
	c.real = (map_scale(x, WIDTH, -2.0, 2.0) * fractol->zoom) + fractol->shift_x;
	c.imaginary = (map_scale(y, HEIGHT, -2.0, 2.0) * fractol->zoom) + fractol->shift_y;
	iter = 0;
	while (iter < fractol->iter_definition)
	{
		// z = z^2 + c (keep iterating to find if converge / diverge)
		z = sum_cmplx(square_cmplx(z), c);
		if (((z.real * z.real) + (z.imaginary * z.imaginary)) > fractol->escape_value)
		{
			color = map_scale(iter, fractol->iter_definition, BLACK, WHITE);
			my_pixel_put(x, y, color, &fractol->img); // color based on iter
			return ;
		}
		iter++;
	}
	my_pixel_put(x, y, BLACK, &fractol->img); // Inside Mandelbrot set, color it black
}

void	render_fractols(t_fractol *fractol)
{
	int x;
	int y;

	y = -1;
	while (++y < HEIGHT)
	{
		x = -1;
		while (++x < WIDTH)
		{
			handle_pixels(x, y, fractol);
		}
	}
	mlx_put_image_to_window(fractol->mlx_connection,
							fractol->mlx_window,
							fractol->img.img_ptr,
							0, 0);
}