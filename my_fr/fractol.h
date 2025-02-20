/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   fractol.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zaakrab <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/20 15:29:50 by zaakrab           #+#    #+#             */
/*   Updated: 2025/02/20 15:29:51 by zaakrab          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef FRACTOL_H
# define FRACTOL_H

# include "libft/libft.h"
# include <stdio.h>
# include <math.h>
# include "minilibx-linux/mlx.h"
# include <X11/X.h>
# include <X11/keysym.h>

#define ERROR_MSG "Usage: \n./fractol mandelbrot <iterations>\nor\n./fractol julia <iterations> <real> <imaginary>\n"
#define ABS(Value) ((Value > 0) * (Value) + (Value < 0) * (-Value))
#define WIDTH 800
#define HEIGHT 800
// #define MAX_ITER 500
#define WHITE 0xFFFFFF
#define BLACK 0x000000

typedef struct s_complex
{
	double	real;
	double	imaginary;
}			t_complex;

typedef struct s_img
{
	void    *img_ptr;
	char	*pixels_ptr;
	int		bits_pp;
	int		endian;
	int		line_len;
}			t_img;

typedef struct s_fractol
{
	void	*mlx_connection;
	void	*mlx_window;
	char	*name;
	t_img	img;

	// todo: hooks
	double	escape_value;
	int		iter_definition;
	double	shift_x;
	double	shift_y;
	double	zoom;
	double	julia_real;
	double	julia_imaginary;
}			t_fractol;

void    	fractol_init(t_fractol  *fractol);
double		map_scale(int pixel, int max_pixel, double min_coord, double max_coord);
t_complex	sum_cmplx(t_complex a, t_complex b);
t_complex	square_cmplx(t_complex a);
double		complex_abs(t_complex z);
double		ft_atodbl(const char *str);
void		render_fractols(t_fractol *fractol);
int			key_handle(int keysym, t_fractol *fractol);
int			close_handle(t_fractol *fractol);
int			mouse_handle(int button, int x, int y, t_fractol *fractol);
// void		ship_pixels(int x, int y, t_fractol *fractol);

#endif
