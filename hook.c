/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   hook.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nuciftci <nuciftci@student.42istanbul.c    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/13 03:02:19 by nuciftci          #+#    #+#             */
/*   Updated: 2025/04/13 06:31:22 by nuciftci         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "fractol.h"

int	key_press(int button, t_fractol *fractol)
{
	if (button == 65363)
		fractol->transfer.x += 50 / fractol->zoom;
	else if (button == 65361)
		fractol->transfer.x -= 50 / fractol->zoom;
	else if (button == 65362)
		fractol->transfer.y -= 50 / fractol->zoom;
	else if (button == 65364)
		fractol->transfer.y += 50 / fractol->zoom;
	else if (button == 65307)
		reset_fract(fractol);
	render_frac(fractol);
	return (0);
}

int	mouse_handling(int button, int x, int y, t_fractol *fractol)
{
	double	zoom_factor;
	double	mouse_re;
	double	mouse_im;

	zoom_factor = 1.1;
	mouse_re = (double)x / fractol->zoom + fractol->transfer.x;
	mouse_im = (double)y / fractol->zoom + fractol->transfer.y;
	if (button == 5)
	{
		fractol->zoom *= zoom_factor;
		fractol->transfer.x = mouse_re - (double)x / fractol->zoom;
		fractol->transfer.y = mouse_im - (double)y / fractol->zoom;
	}
	else if (button == 4)
	{
		fractol->zoom /= zoom_factor;
		fractol->transfer.x = mouse_re - (double)x / fractol->zoom;
		fractol->transfer.y = mouse_im - (double)y / fractol->zoom;
	}
	render_frac(fractol);
	return (0);
}

int	reset_fract(t_fractol *fractol)
{
	if (fractol->image.img)
		mlx_destroy_image(fractol->mlx, fractol->image.img);
	if (fractol->window)
		mlx_destroy_window(fractol->mlx, fractol->window);
	mlx_destroy_display(fractol->mlx);
	free(fractol->mlx);
	exit(0);
	return (0);
}
