#ifndef FRACTOL_H
# define FRACTOL_H

# include "libft/libft.h"
# include <stdio.h>
# include <math.h>
# include "minilibx-linux/mlx.h"

#define ERROR_MSG "Enter either \n./fractol mandelbrot\nor\n./fractol julia <real> <imaginary>\n"
#define WIDTH 800
#define HEIGHT 800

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

}			t_fractol;

void    fractol_init(t_fractol  *fractol);
double	map_scale(int pixel, int max_pixel, double min_coord, double max_coord);


#endif