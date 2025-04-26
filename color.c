/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   color.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nuciftci <nuciftci@student.42istanbul.c    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/13 03:13:15 by nuciftci          #+#    #+#             */
/*   Updated: 2025/04/13 06:04:32 by nuciftci         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "fractol.h"

void	my_mlx_pixel_put(t_image *data, int x, int y, int color)
{
	char	*dst;

	dst = data->addr + (y * data->line_length + x * (data->bits_per_pixel / 8));
	*(unsigned int *)dst = color;
}

int	color(int iter, t_fractol *fractol)
{
	int	color_tab[6];

	color_tab[0] = 0x6A1B3D;
	color_tab[1] = 0x1E3A8A;
	color_tab[2] = 0x3B82F6;
	color_tab[3] = 0xD32F2F;
	color_tab[4] = 0x4F8CC9;
	color_tab[5] = 0x4A6E76;
	return (color_tab[(fractol->color + iter % 6) % 6]);
}
