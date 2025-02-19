#ifndef FRACTOL_H
# define FRACTOL_H

# include "libft/libft.h"
# include <stdio.h>
# include <math.h>
# include "minilibx-linux/mlx.h"

#define ERROR_MSG "Enter either \n./fractol mandelbrot\nor\n./fractol julia <real> <imaginary>\n"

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
	t_img	img;

}			t_fractol;


#endif