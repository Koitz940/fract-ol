/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   hook_julia.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gcassi-d <gcassi-d@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/25 21:07:57 by gcassi-d          #+#    #+#             */
/*   Updated: 2025/10/26 20:05:59 by gcassi-d         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/fractal.h"

int	key_julia_hook(int keycode, t_julia *julia)
{
	if (keycode == XK_Escape)
		free_julia(julia);
	return (0);
}

static void	restart_point_julia(int i, int j, t_julia *julia, t_point *point)
{
	point->pos.re = julia->corner.re + julia->length
		* (t_ftype)(i) / (t_ftype)WIDTH;
	point->pos.im = julia->corner.im - julia->length
		* ((t_ftype)(j) / (t_ftype)WIDTH);
	point->state = 1;
	point->current = point->pos;
	point->iter = 0;
}

void	restart_plane_julia(t_julia *julia, t_point *plane)
{
	int		i;
	int		j;

	j = -1;
	while (++j < HEIGHT)
	{
		i = -1;
		while (++i < WIDTH)
			restart_point_julia(i, j, julia, plane + j * WIDTH + i);
	}
	julia->iter = 0;
}

int	julia_mouse_hook_event(int key, int x, int y, t_julia *julia)
{
	t_complex	z;

	z.re = -1.6;
	z.im = 0.0;
	(void)x;
	(void)y;
	if (key == ZOOM_OUT)
	{
		if (julia->length >= MAX_LENGTH)
			return (0);
		julia->length *= ZOOM_RATE;
		julia->corner.re = z.re - ZOOM_RATE * (z.re - julia->corner.re);
		julia->corner.im = z.im - ZOOM_RATE * (z.im - julia->corner.im);
		restart_plane_julia(julia, julia->plane);
	}
	if (key == ZOOM_IN)
	{
		julia->length /= ZOOM_RATE;
		if (julia->length <= MIN_LENGTH)
			julia->length = MIN_LENGTH;
		julia->corner.re = z.re - (z.re - julia->corner.re) / ZOOM_RATE;
		julia->corner.im = z.im - (z.im - julia->corner.im) / ZOOM_RATE;
		restart_plane_julia(julia, julia->plane);
	}
	return (0);
}
