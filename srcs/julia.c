/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   julia.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gcassi-d <gcassi-d@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/25 21:09:50 by gcassi-d          #+#    #+#             */
/*   Updated: 2025/10/26 18:29:12 by gcassi-d         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/fractal.h"

t_point	init_point_julia(int i, int j, t_complex corner, t_ftype length)
{
	t_point		point;
	t_complex	pos;

	point.x = i;
	point.y = j;
	pos.re = corner.re + length * (t_ftype)(i) / (t_ftype)WIDTH;
	pos.im = corner.im - length * ((t_ftype)(j) / (t_ftype)WIDTH);
	point.state = 1;
	point.pos = pos;
	point.current = pos;
	point.iter = 0;
	return (point);
}

t_point	*init_plane_julia(t_complex corner, t_ftype length)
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
			plane[j * WIDTH + i] = init_point_julia(i, j, corner, length);
	}
	return (plane);
}

void	paint_julia(t_julia *julia)
{
	int	i;

	i = -1;
	while (++i < WIDTH * HEIGHT)
	{
		if (julia->plane[i].state)
		{
			if (module(julia->plane[i].current) > 4.0)
			{
				julia->plane[i].state = 0;
				set_colour_julia(julia, julia->plane + i);
			}
			else
				paint_black_julia(julia, julia->plane + i);
		}
	}
	mlx_put_image_to_window(julia->mlx, julia->window, julia->img, 0, 0);
}

int	next_iter_julia(t_julia *julia)
{
	int		i;
	int		it;

	i = -1;
	while (++i < WIDTH * HEIGHT)
	{
		if (julia->plane[i].state)
		{
			it = -1;
			while (++it < ITER_AM && module(julia->plane[i].current) < 4.0)
			{
				square(&julia->plane[i].current);
				comp_sum_assign(&julia->plane[i].current,
					julia->c);
			}
			julia->plane[i].iter = it;
		}
	}
	paint_julia(julia);
	julia->iter += ITER_AM;
	return (0);
}

void	julia(t_complex c)
{
	t_julia		julia;
	t_complex	temp;

	julia.mlx = mlx_init();
	julia.window = mlx_new_window(julia.mlx, WIDTH, HEIGHT, "Julia Set");
	temp.re = -2.1;
	temp.im = 1.1;
	julia.corner = temp;
	julia.length = 4.0;
	julia.plane = init_plane_julia(julia.corner, julia.length);
	julia.c = c;
	if (!julia.plane)
		free_julia(&julia);
	julia.img = mlx_new_image(julia.mlx, WIDTH, HEIGHT);
	julia.iter = 0;
	julia.img_addr = mlx_get_data_addr(julia.img, &julia.bits_per_pixel,
			&julia.img_length, &julia.endian);
	mlx_loop_hook(julia.mlx, next_iter_julia, &julia);
	mlx_hook(julia.window, 17, 0, free_julia, &julia);
	mlx_key_hook(julia.window, key_julia_hook, &julia);
	mlx_mouse_hook(julia.window, julia_mouse_hook_event, &julia);
	mlx_loop(julia.mlx);
}
