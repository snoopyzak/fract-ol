#include "fractol.h"

double	map_scale(int pixel, int max_pixel, double min_coord, double max_coord)
{
	return min_coord + (double)pixel / max_pixel * (max_coord - min_coord);
}

t_complex	sum_cmplx(t_complex a, t_complex b)
{
	t_complex result;

	result.real = a.real + b.real;
	result.imaginary = a.imaginary + b.imaginary;
	return (result);
}

t_complex	square_cmplx(t_complex a)
{
	t_complex result;
	// (a + bi)^2 = (a + bi) * (a + bi) = a^2 + abi + abi + b^2 * i^2 = a^2 - b^2 + 2abi
	result.real = a.real * a.real - a.imaginary * a.imaginary;
	result.imaginary = 2 * a.real * a.imaginary;
	return (result);
}