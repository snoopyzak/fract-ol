/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   fract_render.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zaakrab <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/20 15:30:04 by zaakrab           #+#    #+#             */
/*   Updated: 2025/02/20 15:30:05 by zaakrab          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "fractol.h"

static void	my_pixel_put(int x, int y, int color, t_img *img)
{
	int	offset;

	offset = (y * img->line_len + x * (img->bits_pp / 8));
	*(unsigned int *)(img->pixels_ptr + offset) = color;
}

static void	fractal_choice(t_complex *z, t_complex *c, t_fractol *fractol)
{
	if (!ft_strncmp(fractol->name, "julia", 5))
	{
		c->real = fractol->julia_real;
		c->imaginary = fractol->julia_imaginary;
	}
	else if (!ft_strncmp(fractol->name, "dendrite", 8))
	{
		c->real = 0;
		c->imaginary = 1;
	}
	else
	{
		c->real = z->real;
		c->imaginary = z->imaginary;
	}
}

static void	handle_pixels(int x, int y, t_fractol *fractol)
{
	t_complex	z;
	t_complex	c;
	int			iter;
	int			color;

	z.real = (map_scale(x, WIDTH,
				-2.0, 2.0) * fractol->zoom) + fractol->shift_x;
	z.imaginary = (map_scale(y, HEIGHT,
				-2.0, 2.0) * fractol->zoom) + fractol->shift_y;
	fractal_choice(&z, &c, fractol);
	iter = 0;
	while (iter < fractol->iter_def)
	{
		// z = z^2 + c (keep iterating to find if converge / diverge)
		z = sum_cmplx(square_cmplx(z), c);
		if (((z.real * z.real) + (z.imaginary * z.imaginary))
			> fractol->escape_value)
		{
			color = map_scale(iter, fractol->iter_def, BLACK, WHITE);
			my_pixel_put(x, y, color, &fractol->img);
			return ;
		}
		iter++;
	}
	my_pixel_put(x, y, BLACK, &fractol->img);
}

static void	ship_pixels(int x, int y, t_fractol *fractol)
{
	t_complex	z;
	t_complex	c;
	int			itr_clr[2];

	z.real = (map_scale(x, WIDTH,
				-2.0, 2.0) * fractol->zoom) + fractol->shift_x;
	z.imaginary = (map_scale(y, HEIGHT,
				-2.0, 2.0) * fractol->zoom) + fractol->shift_y;
	fractal_choice(&z, &c, fractol);
	itr_clr[0] = 0;
	while (itr_clr[0] < fractol->iter_def)
	{
		z.real = fabs(z.real);
		z.imaginary = fabs(z.imaginary);
		z = sum_cmplx(square_cmplx(z), c);
		if (((z.real * z.real) + (z.imaginary * z.imaginary))
			> fractol->escape_value)
		{
			itr_clr[1] = map_scale(itr_clr[0], fractol->iter_def, BLACK, WHITE);
			my_pixel_put(x, y, itr_clr[1], &fractol->img); // color based on iteration count
			return ;
		}
		itr_clr[0]++;
	}
	my_pixel_put(x, y, BLACK, &fractol->img);
}

void	render_fractols(t_fractol *fractol)
{
	char	*iter_str;
	int		x;
	int		y;

	y = -1;
	while (++y < HEIGHT)
	{
		x = -1;
		while (++x < WIDTH)
		{
			if (!ft_strncmp(fractol->name, "burning_ship", 13))
				ship_pixels(x, y, fractol);
			else
				handle_pixels(x, y, fractol);
		}
	}
	mlx_put_image_to_window(fractol->mlx_connection,
		fractol->mlx_window,
		fractol->img.img_ptr, 0, 0);
	iter_str = ft_itoa(fractol->iter_def);
	if (!iter_str)
		return ;
	mlx_string_put(fractol->mlx_connection,
		fractol->mlx_window, 20, 20, WHITE, iter_str);
	free(iter_str);
}
