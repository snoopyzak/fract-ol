#include "fractol.h"

double	map_scale(int pixel, int max_pixel, double min_coord, double max_coord)
{
	return min_coord + (double)pixel / max_pixel * (max_coord - min_coord);
}