#include "fractol.h"

// init mlx, events and hooks data
void    fractol_init(t_fractol  *fractol)
{
    fractol->mlx_connection = mlx_init();
    if (fractol->mlx_connection == NULL)
        alloc_err();
    fractol->mlx_window = mlx_new_window(fractol->mlx_connection, WIDTH, HEIGHT, "fract-ol");
}