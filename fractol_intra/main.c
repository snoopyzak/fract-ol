/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zaakrab <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/20 15:30:11 by zaakrab           #+#    #+#             */
/*   Updated: 2025/02/20 15:30:12 by zaakrab          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "fractol.h"

int	main(int ac, char **av)
{
	t_fractol	fractol;

	if (ac == 5 && !ft_strncmp(av[1], "julia", 5)
		|| (ac == 3 && !ft_strncmp(av[1], "mandelbrot", 10)
			|| (ac == 3 && !ft_strncmp(av[1], "dendrite", 8))
			|| (ac == 3 && !ft_strncmp(av[1], "burning_ship", 13))))
	{
		fractol.name = av[1];
		fractol.iter_def = ft_atoi(av[2]);
		if (!ft_strncmp(av[1], "julia", 5))
		{
			fractol.julia_real = ft_atodbl(av[3]);
			fractol.julia_imaginary = ft_atodbl(av[4]);
		}
		fractol_init(&fractol);
		render_fractols(&fractol);
		mlx_loop(fractol.mlx_connection);
	}
	ft_putstr_fd("Usage: \n./fractol mandelbrot <iterations>\n"
		"or\n./fractol julia <iterations> <real> <imaginary>\n"
		"bonus: ./fractol [dendrite | burning_ship] <iterations>\n",
		STDERR_FILENO);
	exit(EXIT_FAILURE);
}
