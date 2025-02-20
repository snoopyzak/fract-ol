/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   event_handler.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zaakrab <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/20 15:29:43 by zaakrab           #+#    #+#             */
/*   Updated: 2025/02/20 15:29:44 by zaakrab          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "fractol.h"

int	close_handle(t_fractol *fractol)
{
	mlx_destroy_image(fractol->mlx_connection, fractol->img.img_ptr);
	mlx_destroy_window(fractol->mlx_connection, fractol->mlx_window);
	mlx_destroy_display(fractol->mlx_connection);
	free(fractol->mlx_connection);
	exit(EXIT_SUCCESS);
}

int	key_handle(int keysym, t_fractol *fractol)
{
	if (keysym == XK_Escape)
		close_handle(fractol);
	else if (keysym == XK_Left)
		fractol->shift_x -= (0.5 * fractol->zoom);
	else if (keysym == XK_Right)
		fractol->shift_x += (0.5 * fractol->zoom);
	else if (keysym == XK_Up)
		fractol->shift_y -= (0.5 * fractol->zoom);
	else if (keysym == XK_Down)
		fractol->shift_y += (0.5 * fractol->zoom);
	else if (keysym == XK_plus || keysym == 112)
		fractol->iter_definition += 10;
	else if (keysym == XK_minus || keysym == 109)
		fractol->iter_definition -= 10;
	render_fractols(fractol);
	return (0);
}

int	mouse_handle(int button, int x, int y, t_fractol *fractol)
{
	double	mouse_x;
	double	mouse_y;
	double	zoom_factor;

	mouse_x = (map_scale(x, WIDTH,
				-2.0, 2.0) * fractol->zoom) + fractol->shift_x;
	mouse_y = (map_scale(y, HEIGHT,
				-2.0, 2.0) * fractol->zoom) + fractol->shift_y;
	if (button == 5)
		fractol->zoom *= 1.1;
	else if (button == 4)
		fractol->zoom /= 1.1;
	zoom_factor = fractol->zoom;
	fractol->shift_x = mouse_x - (map_scale(x, WIDTH,
				-2.0, 2.0) * zoom_factor);
	fractol->shift_y = mouse_y - (map_scale(y, HEIGHT,
				-2.0, 2.0) * zoom_factor);
	render_fractols(fractol);
	return (0);
}
