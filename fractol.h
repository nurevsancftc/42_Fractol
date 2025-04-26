/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   fractol.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nuciftci <nuciftci@student.42istanbul.c    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/13 06:07:36 by nuciftci          #+#    #+#             */
/*   Updated: 2025/04/13 14:04:38 by nuciftci         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef FRACTOL_H
# define FRACTOL_H

# include "./minilibx-linux/mlx.h"
# include <unistd.h>
# include <stdlib.h>

# define SIZE 800

typedef struct s_complex
{
	double	x;
	double	y;
}				t_complex;

typedef struct s_image
{
	void	*img;
	char	*addr;
	int		bits_per_pixel;
	int		line_length;
	int		endian;
}			t_image;

typedef struct s_fractol
{
	void		*mlx;
	void		*window;
	char		*name;
	t_image		image;
	t_complex	transfer;
	t_complex	julia;
	double		zoom;
	int			max_iter;
	int			color;
}				t_fractol;

void		argument_check(int argc, char **argv);
void		render_frac(t_fractol *fractol);
void		my_mlx_pixel_put(t_image *data, int x, int y, int color);
int			reset_fract(t_fractol *fractol);
int			key_press(int button, t_fractol *fractol);
int			ft_strncmp(char *s1, char *s2, size_t n);
int			check(char *s);
int			mouse_handling(int button, int x, int y, t_fractol *fractol);
int			color(int iter, t_fractol *fractol);
t_complex	add_complex(t_complex a, t_complex b);
t_complex	square_complex(t_complex z);
double		mod(t_complex z);
double		ft_atod(char *s);

#endif
