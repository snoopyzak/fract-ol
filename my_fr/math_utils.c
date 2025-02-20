/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   math_utils.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zaakrab <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/20 15:30:16 by zaakrab           #+#    #+#             */
/*   Updated: 2025/02/20 15:30:18 by zaakrab          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "fractol.h"

double	map_scale(int pixel, int max_pixel, double min_coord, double max_coord)
{
	return min_coord + (double)pixel / max_pixel * (max_coord - min_coord);
}

t_complex	sum_cmplx(t_complex a, t_complex b)
{
	t_complex int_partult;

	int_partult.real = a.real + b.real;
	int_partult.imaginary = a.imaginary + b.imaginary;
	return (int_partult);
}

t_complex	square_cmplx(t_complex a)
{
	t_complex int_partult;
	// (a + bi)^2 = (a + bi) * (a + bi) = a^2 + abi + abi + b^2 * i^2 = a^2 - b^2 + 2abi
	int_partult.real = a.real * a.real - a.imaginary * a.imaginary;
	int_partult.imaginary = 2 * a.real * a.imaginary;
	return (int_partult);
}

double	complex_abs(t_complex z)
{
	return (sqrt(z.real * z.real + z.imaginary * z.imaginary));
}

double	ft_atodbl(const char *str)
{
	long	int_part;
	double	fractional_part;
	double	power;
	int		sign;

	sign = 1;
	int_part = 0;
	fractional_part = 0;
	power = 1;
	while (*str == ' ' || (*str >= 9 && *str <= 13))
		str++;
	if (*str == '+' || *str == '-')
		if (*str++ == '-')
			sign = -1;
	while (*str >= '0' && *str <= '9')
		int_part = int_part * 10 + *str++ - '0';
	if (*str == '.')
		str++;
	while (*str != 0)
	{
		power /= 10;
		fractional_part += (*str++ - '0') * power;
	}
	return ((int_part + fractional_part) * sign);
}
