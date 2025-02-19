#include "fractol.h"

void	handle_pixels(int x, int y, t_fractol *fractol)
{
	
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
}