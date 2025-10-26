/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   hook_fractal_bonus.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gcassi-d <gcassi-d@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/26 19:31:00 by gcassi-d          #+#    #+#             */
/*   Updated: 2025/10/26 19:46:49 by gcassi-d         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/fractal_bonus.h"

int	key_fractal_hook(int keycode, t_fractal *fractal)
{
	if (keycode == XK_Escape)
		free_fractal(fractal);
	else if (keycode == 65362 || keycode == XK_w)
		move_fractal(fractal, UP);
	else if (keycode == 65364 || keycode == XK_s)
		move_fractal(fractal, DOWN);
	else if (keycode == 65361 || keycode == XK_a)
		move_fractal(fractal, LEFT);
	else if (keycode == 65363 || keycode == XK_d)
		move_fractal(fractal, RIGHT);
	return (0);
}

static void	restart_point_fractal(int i,
		int j, t_fractal *fractal, t_point *point)
{
	point->pos.re = fractal->corner.re + fractal->length
		* (t_ftype)(i) / (t_ftype)WIDTH;
	point->pos.im = fractal->corner.im - fractal->length
		* ((t_ftype)(j) / (t_ftype)WIDTH);
	point->state = 1;
	if (fractal->type == 1)
		point->current = fractal->c;
	else
		point->current = point->pos;
	point->iter = 0;
	point->iter = 0;
}

void	restart_plane_fractal(t_fractal *fractal, t_point *plane)
{
	int		i;
	int		j;

	j = -1;
	while (++j < HEIGHT)
	{
		i = -1;
		while (++i < WIDTH)
			restart_point_fractal(i, j, fractal, plane + j * WIDTH + i);
	}
	fractal->iter = 0;
}

int	fractal_mouse_hook_event(int key, int x, int y, t_fractal *fractal)
{
	t_complex	z;

	z = fractal->plane[y * WIDTH + x].pos;
	if (key == ZOOM_OUT)
	{
		if (fractal->length >= MAX_LENGTH)
			return (0);
		fractal->length *= ZOOM_RATE;
		fractal->corner.re = z.re - ZOOM_RATE * (z.re - fractal->corner.re);
		fractal->corner.im = z.im - ZOOM_RATE * (z.im - fractal->corner.im);
		restart_plane_fractal(fractal, fractal->plane);
	}
	if (key == ZOOM_IN)
	{
		fractal->length /= ZOOM_RATE;
		if (fractal->length <= MIN_LENGTH)
			fractal->length = MIN_LENGTH;
		fractal->corner.re = z.re - (z.re - fractal->corner.re) / ZOOM_RATE;
		fractal->corner.im = z.im - (z.im - fractal->corner.im) / ZOOM_RATE;
		restart_plane_fractal(fractal, fractal->plane);
	}
	return (0);
}
