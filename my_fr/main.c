#include "fractol.h"

// simple start, what needs to happen in order for the app to kick off!

int main(int ac, char **av)
{
	t_fractol fractol;

	if ((ac == 2 && !ft_strncmp(av[1], "mandelbrot", 10))
		|| (ac == 4 && !ft_strncmp(av[1], "julia", 5)))
	{
		fractol.name = av[1];
		// start the app
		fractol_init(&fractol);
		render_fractols(&fractol);
		mlx_loop(fractol.mlx_connection);

	}
	else
	{
		ft_putstr_fd("Usage: ./fractol [mandelbrot | julia <real> <imaginary>]\n", STDERR_FILENO);
		exit(EXIT_FAILURE);
	}
}