#include "fractol.h"

// simple start, what needs to happen in order for the app to kick off!

int main(int ac, char **av)
{
	if ((ac == 2 && !ft_strncmp(av[1], "mandelbrot", 10))
		|| (ac == 4 && !ft_strncmp(av[1], "julia", 5)))
	{
		// start the app

	}
	else
	{
		ft_putstr_fd("Usage: ./fractol [mandelbrot | julia <real> <imaginary>]\n", STDERR_FILENO);
		exit(EXIT_FAILURE);
	}
}