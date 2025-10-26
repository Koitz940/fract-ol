/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   move.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gcassi-d <gcassi-d@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/26 14:46:44 by gcassi-d          #+#    #+#             */
/*   Updated: 2025/10/26 18:29:25 by gcassi-d         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/fractal.h"

static t_complex	choose_mandel(t_mandel *mandel, int keycode)
{
	t_complex	comp;
	t_ftype		move;

	comp = zero();
	move = MOVE_RATE * mandel->length / LENGTH;
	if (keycode == UP)
		comp.im = move;
	else if (keycode == DOWN)
		comp.im = -move;
	else if (keycode == LEFT)
		comp.re = -move;
	else if (keycode == RIGHT)
		comp.re = move;
	return (comp);
}

static t_complex	choose_julia(t_julia *julia, int keycode)
{
	t_complex	comp;
	t_ftype		move;

	comp = zero();
	move = MOVE_RATE * julia->length / LENGTH;
	if (keycode == UP)
		comp.im = move;
	else if (keycode == DOWN)
		comp.im = -move;
	else if (keycode == LEFT)
		comp.re = -move;
	else if (keycode == RIGHT)
		comp.re = move;
	return (comp);
}

void	move_mandel(t_mandel *mandel, int keycode)
{
	comp_sum_assign(&mandel->corner, choose_mandel(mandel, keycode));
	restart_plane_mandel(mandel, mandel->plane);
}

void	move_julia(t_julia *julia, int keycode)
{
	comp_sum_assign(&julia->corner, choose_julia(julia, keycode));
	restart_plane_julia(julia, julia->plane);
}
