/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   fractol.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nuciftci <nuciftci@student.42istanbul.c    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/13 02:50:29 by nuciftci          #+#    #+#             */
/*   Updated: 2025/04/13 14:06:13 by nuciftci         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "fractol.h"

static void	initialization_fractol(t_fractol *fractol)
{
	fractol->max_iter = 100;
	fractol->color = 1;
	fractol->zoom = SIZE / 4;
	fractol->transfer.x = -SIZE / (2.0 * fractol->zoom);
	fractol->transfer.y = -SIZE / (2.0 * fractol->zoom);
}

static void	open_window(t_fractol *fractol, char *name)
{
	fractol->name = name;
	fractol->mlx = mlx_init();
	fractol->window = mlx_new_window(fractol->mlx, SIZE, SIZE, fractol->name);
	fractol->image.img = mlx_new_image(fractol->mlx, SIZE, SIZE);
	fractol->image.addr = mlx_get_data_addr(fractol->image.img,
			&(fractol->image.bits_per_pixel), &(fractol->image.line_length),
			&(fractol->image.endian));
	mlx_key_hook(fractol->window, key_press, fractol);
	mlx_mouse_hook(fractol->window, mouse_handling, fractol);
	mlx_hook(fractol->window, 17, 0L, reset_fract, fractol);
}

static void	invalid_use(void)
{
	write(2, "Usage: ./fractol mandelbrot\n", 28);
	write(2, "       ./fractol julia\n", 23);
	write(2, "       ./fractol julia <real> <imaginary>\n", 42);
	exit(1);
}

void	argument_check(int argc, char **argv)
{
	if (argc < 2)
		invalid_use();
	if (ft_strncmp(argv[1], "mandelbrot", 11) && argc == 2)
		return ;
	if (ft_strncmp(argv[1], "julia", 6) && (argc == 2 || argc == 4))
	{
		if (argc == 2)
			return ;
		if (argc == 4 && check(argv[2]) && check(argv[3]))
			return ;
	}
	invalid_use();
}

int	main(int argc, char **argv)
{
	t_fractol	fractol;

	argument_check(argc, argv);
	initialization_fractol(&fractol);
	open_window(&fractol, argv[1]);
	if (argc == 2 && ft_strncmp(argv[1], "mandelbrot", 11))
		render_frac(&fractol);
	else if (ft_strncmp(argv[1], "julia", 6))
	{
		if (argc == 2)
		{
			fractol.julia.x = 0.4;
			fractol.julia.y = 0.4;
		}
		else if (argc == 4)
		{
			fractol.julia.x = ft_atod(argv[2]);
			fractol.julia.y = ft_atod(argv[3]);
		}
		render_frac(&fractol);
	}
	mlx_loop(fractol.mlx);
	reset_fract(&fractol);
}
