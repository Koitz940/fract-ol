/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   hook_mandel.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gcassi-d <gcassi-d@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/23 18:54:46 by gcassi-d          #+#    #+#             */
/*   Updated: 2025/10/26 18:39:58 by gcassi-d         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/fractal.h"

int	key_mandel_hook(int keycode, t_mandel *mandel)
{
	if (keycode == XK_Escape)
		free_mandelbrot(mandel);
	return (0);
}

static void	restart_point_mandel(int i, int j, t_mandel *mandel, t_point *point)
{
	point->pos.re = mandel->corner.re + mandel->length
		* (t_ftype)(i) / (t_ftype)WIDTH;
	point->pos.im = mandel->corner.im - mandel->length
		* ((t_ftype)(j) / (t_ftype)WIDTH);
	point->state = 1;
	point->current = zero();
	point->iter = 0;
}

void	restart_plane_mandel(t_mandel *mandel, t_point *plane)
{
	int		i;
	int		j;

	j = -1;
	while (++j < HEIGHT)
	{
		i = -1;
		while (++i < WIDTH)
			restart_point_mandel(i, j, mandel, plane + j * WIDTH + i);
	}
	mandel->iter = 0;
}

int	mandel_mouse_hook_event(int key, int x, int y, t_mandel *mandel)
{
	t_complex	z;

	z.re = -1.6;
	z.im = 0.0;
	(void)x;
	(void)y;
	if (key == ZOOM_OUT)
	{
		if (mandel->length >= MAX_LENGTH)
			return (0);
		mandel->length *= ZOOM_RATE;
		mandel->corner.re = z.re - ZOOM_RATE * (z.re - mandel->corner.re);
		mandel->corner.im = z.im - ZOOM_RATE * (z.im - mandel->corner.im);
		restart_plane_mandel(mandel, mandel->plane);
	}
	if (key == ZOOM_IN)
	{
		mandel->length /= ZOOM_RATE;
		if (mandel->length <= MIN_LENGTH)
			mandel->length = MIN_LENGTH;
		mandel->corner.re = z.re - (z.re - mandel->corner.re) / ZOOM_RATE;
		mandel->corner.im = z.im - (z.im - mandel->corner.im) / ZOOM_RATE;
		restart_plane_mandel(mandel, mandel->plane);
	}
	return (0);
}
