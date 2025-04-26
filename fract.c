/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   fract.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nuciftci <nuciftci@student.42istanbul.c    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/13 03:11:56 by nuciftci          #+#    #+#             */
/*   Updated: 2025/04/13 06:30:47 by nuciftci         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "fractol.h"

static void	julia(t_fractol *fractol, int x, int y)
{
	t_complex	z;
	t_complex	c;
	int			iter;

	c.x = fractol->julia.x;
	c.y = fractol->julia.y;
	z.x = x / fractol->zoom + fractol->transfer.x;
	z.y = y / fractol->zoom + fractol->transfer.y;
	iter = -1;
	while (++iter < fractol->max_iter)
	{
		z = add_complex(square_complex(z), c);
		if (mod(z) >= 4.0)
			break ;
	}
	if (iter == fractol->max_iter)
		my_mlx_pixel_put(&(fractol->image), x, y, 0x000000);
	else
		my_mlx_pixel_put(&(fractol->image), x, y, color(iter, fractol));
}

static void	mandelbrot(t_fractol *fractol, int x, int y)
{
	t_complex	z;
	t_complex	c;
	int			iter;

	z.x = 0;
	z.y = 0;
	c.x = x / fractol->zoom + fractol->transfer.x;
	c.y = y / fractol->zoom + fractol->transfer.y;
	iter = -1;
	while (++iter < fractol->max_iter)
	{
		z = add_complex(square_complex(z), c);
		if (mod(z) >= 4.0)
			break ;
	}
	if (iter == fractol->max_iter)
		my_mlx_pixel_put(&(fractol->image), x, y, 0x000000);
	else
		my_mlx_pixel_put(&(fractol->image), x, y, color(iter, fractol));
}

void	render_frac(t_fractol *fractol)
{
	int	x;
	int	y;

	x = -1;
	while (++x < SIZE)
	{
		y = -1;
		while (++y < SIZE)
		{
			if (ft_strncmp(fractol->name, "mandelbrot", 11))
				mandelbrot(fractol, x, y);
			else if (ft_strncmp(fractol->name, "julia", 6))
				julia(fractol, x, y);
		}
	}
	mlx_put_image_to_window(fractol->mlx,
		fractol->window, fractol->image.img, 0, 0);
}
