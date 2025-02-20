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

int main(int ac, char **av)
{
	t_fractol fractol;

	if (ac == 5 && !ft_strncmp(av[1], "julia", 5))
	{
		fractol.name = av[1];
		fractol.iter_definition = ft_atoi(av[2]);
		fractol.julia_real = ft_atodbl(av[3]);
		fractol.julia_imaginary = ft_atodbl(av[4]);
		fractol_init(&fractol);
		render_fractols(&fractol);
		mlx_loop(fractol.mlx_connection);
	}
	else if ((ac == 3 && !ft_strncmp(av[1], "mandelbrot", 10))
			|| (ac == 3 && !ft_strncmp(av[1], "dendrite", 8))
			|| (ac == 3 && !ft_strncmp(av[1], "burning_ship", 13)))
	{
		fractol.name = av[1];
		fractol.iter_definition = ft_atoi(av[2]);
		fractol_init(&fractol);
		render_fractols(&fractol);
		mlx_loop(fractol.mlx_connection);
	}
	else
	{
		ft_putstr_fd(ERROR_MSG, STDERR_FILENO);
		exit(EXIT_FAILURE);
	}
}
