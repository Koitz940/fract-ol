/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   mandelbrot.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gcassi-d <gcassi-d@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/22 23:09:32 by gcassi-d          #+#    #+#             */
/*   Updated: 2025/10/26 18:29:17 by gcassi-d         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/fractal.h"

t_point	init_point_mandel(int i, int j, t_complex corner, t_ftype length)
{
	t_point		point;
	t_complex	pos;

	point.x = i;
	point.y = j;
	pos.re = corner.re + length * (t_ftype)(i) / (t_ftype)WIDTH;
	pos.im = corner.im - length * ((t_ftype)(j) / (t_ftype)WIDTH);
	point.state = 1;
	point.pos = pos;
	point.current = zero();
	point.iter = 0;
	return (point);
}

t_point	*init_plane_mandel(t_complex corner, t_ftype length)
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
			plane[j * WIDTH + i] = init_point_mandel(i, j, corner, length);
	}
	return (plane);
}

void	paint_mandel(t_mandel *mandel)
{
	int	i;

	i = -1;
	while (++i < WIDTH * HEIGHT)
	{
		if (mandel->plane[i].state)
		{
			if (module(mandel->plane[i].current) > 4.0)
			{
				mandel->plane[i].state = 0;
				set_colour_mandelbrot(mandel, mandel->plane + i);
			}
			else
				paint_black_mandel(mandel, mandel->plane + i);
		}
	}
	mlx_put_image_to_window(mandel->mlx, mandel->window, mandel->img, 0, 0);
}

int	next_iter_mandel(t_mandel *mandel)
{
	int		i;
	int		it;

	i = -1;
	while (++i < WIDTH * HEIGHT)
	{
		if (mandel->plane[i].state)
		{
			it = -1;
			while (++it < ITER_AM && module(mandel->plane[i].current) < 4.0)
			{
				square(&mandel->plane[i].current);
				comp_sum_assign(&mandel->plane[i].current,
					mandel->plane[i].pos);
			}
			mandel->plane[i].iter = it;
		}
	}
	paint_mandel(mandel);
	mandel->iter += ITER_AM;
	return (0);
}

void	mandelbrot(void)
{
	t_mandel	mandel;
	t_complex	temp;

	mandel.mlx = mlx_init();
	mandel.window = mlx_new_window(mandel.mlx, WIDTH, HEIGHT, "Mandelbrot Set");
	temp.re = RE0;
	temp.im = IM0;
	mandel.corner = temp;
	mandel.length = LENGTH;
	mandel.plane = init_plane_mandel(mandel.corner, mandel.length);
	if (!mandel.plane)
		free_mandelbrot(&mandel);
	mandel.img = mlx_new_image(mandel.mlx, WIDTH, HEIGHT);
	mandel.iter = 0;
	mandel.img_addr = mlx_get_data_addr(mandel.img, &mandel.bits_per_pixel,
			&mandel.img_length, &mandel.endian);
	mlx_loop_hook(mandel.mlx, next_iter_mandel, &mandel);
	mlx_key_hook(mandel.window, key_mandel_hook, &mandel);
	mlx_hook(mandel.window, 17, 0, free_mandelbrot, &mandel);
	mlx_mouse_hook(mandel.window, mandel_mouse_hook_event, &mandel);
	mlx_loop(mandel.mlx);
}
