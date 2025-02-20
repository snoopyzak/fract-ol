/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   fract_init.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zaakrab <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/20 15:29:58 by zaakrab           #+#    #+#             */
/*   Updated: 2025/02/20 15:29:59 by zaakrab          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "fractol.h"

static void	alloc_err(void)
{
	ft_putstr_fd("Error: malloc failed\n", STDERR_FILENO);
	exit(EXIT_FAILURE);
}

static void	data_init(t_fractol *fractol)
{
	fractol->escape_value = 4.0;
	fractol->shift_x = 0.0;
	fractol->shift_y = 0.0;
	fractol->zoom = 1.0;
}

static void	events_init(t_fractol *fractol)
{
	mlx_hook(fractol->mlx_window,
			KeyPress,
			KeyPressMask,
			key_handle,
			fractol);
	mlx_hook(fractol->mlx_window,
			ButtonPress,
			ButtonPressMask,
			mouse_handle,
			fractol);
	mlx_hook(fractol->mlx_window,
			DestroyNotify,
			StructureNotifyMask,
			close_handle,
			fractol);
}

// init mlx, events and hooks data
void    fractol_init(t_fractol  *fractol)
{
	fractol->mlx_connection = mlx_init();
	if (fractol->mlx_connection == NULL)
		alloc_err();
	fractol->mlx_window = mlx_new_window(fractol->mlx_connection, WIDTH, HEIGHT, fractol->name);
	if (fractol->mlx_window == NULL)
	{
		mlx_destroy_display(fractol->mlx_connection);
		free(fractol->mlx_connection);
	}
	fractol->img.img_ptr = mlx_new_image(fractol->mlx_connection, WIDTH, HEIGHT);
	if (fractol->img.img_ptr == NULL)
	{
		mlx_destroy_window(fractol->mlx_connection, fractol->mlx_window);
		mlx_destroy_display(fractol->mlx_connection);
		free(fractol->mlx_connection);
		alloc_err();
	}
	fractol->img.pixels_ptr = mlx_get_data_addr(fractol->img.img_ptr,
												&fractol->img.bits_pp,
												&fractol->img.line_len,
												&fractol->img.endian);
	events_init(fractol);
	data_init(fractol);
}
