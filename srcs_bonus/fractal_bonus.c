/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   fractal_bonus.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gcassi-d <gcassi-d@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/26 19:05:49 by gcassi-d          #+#    #+#             */
/*   Updated: 2025/10/26 19:38:20 by gcassi-d         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/fractal_bonus.h"

static t_point	init_point_fractal(int i, int j, t_fractal *fractal)
{
	t_point		point;
	t_complex	pos;

	point.x = i;
	point.y = j;
	pos.re = fractal->corner.re + fractal->length
		* (t_ftype)(i) / (t_ftype)WIDTH;
	pos.im = fractal->corner.im - fractal->length
		* ((t_ftype)(j) / (t_ftype)WIDTH);
	point.state = 1;
	point.pos = pos;
	if (fractal->type == 1)
		point.current = fractal->c;
	else
		point.current = pos;
	point.iter = 0;
	return (point);
}

static t_point	*init_plane_fractal(t_fractal *fractal)
{
	t_point	*plane;
	int		i;
	int		j;

	plane = malloc(sizeof(t_point) * WIDTH * HEIGHT);
	if (!plane)
		return (NULL);
	j = -1;
	while (++j < HEIGHT)
	{
		i = -1;
		while (++i < WIDTH)
			plane[j * WIDTH + i] = init_point_fractal(i, j, fractal);
	}
	return (plane);
}

static void	paint_fractal(t_fractal *fractal)
{
	int	i;

	i = -1;
	while (++i < WIDTH * HEIGHT)
	{
		if (fractal->plane[i].state)
		{
			if (module(fractal->plane[i].current) > 4.0)
			{
				fractal->plane[i].state = 0;
				set_colour_fractal(fractal, fractal->plane + i);
			}
			else
				paint_black_fractal(fractal, fractal->plane + i);
		}
	}
	mlx_put_image_to_window(fractal->mlx, fractal->window, fractal->img, 0, 0);
}

int	next_iter_fractal(t_fractal *fractal)
{
	int		i;
	int		it;

	i = -1;
	while (++i < WIDTH * HEIGHT)
	{
		if (fractal->plane[i].state)
		{
			it = -1;
			while (++it < ITER_AM && module(fractal->plane[i].current) < 4.0)
			{
				square(&fractal->plane[i].current);
				if (fractal->type == 1)
					comp_sum_assign(&fractal->plane[i].current,
						fractal->plane[i].pos);
				else
					comp_sum_assign(&fractal->plane[i].current,
						fractal->c);
			}
			fractal->plane[i].iter = it;
		}
	}
	paint_fractal(fractal);
	fractal->iter += ITER_AM;
	return (0);
}

void	fractal(int type, t_complex c)
{
	t_fractal	fractal;
	t_complex	temp;

	fractal.mlx = mlx_init();
	fractal.window = mlx_new_window(fractal.mlx, WIDTH, HEIGHT, "fract'ol");
	fractal.type = type;
	fractal.c = c;
	temp.re = RE0;
	temp.im = IM0;
	fractal.corner = temp;
	fractal.length = LENGTH;
	fractal.plane = init_plane_fractal(&fractal);
	if (!fractal.plane)
		free_fractal(&fractal);
	fractal.img = mlx_new_image(fractal.mlx, WIDTH, HEIGHT);
	fractal.iter = 0;
	fractal.img_addr = mlx_get_data_addr(fractal.img, &fractal.bits_per_pixel,
			&fractal.img_length, &fractal.endian);
	mlx_loop_hook(fractal.mlx, next_iter_fractal, &fractal);
	mlx_key_hook(fractal.window, key_fractal_hook, &fractal);
	mlx_hook(fractal.window, 17, 0, free_fractal, &fractal);
	mlx_mouse_hook(fractal.window, fractal_mouse_hook_event, &fractal);
	mlx_loop(fractal.mlx);
}
