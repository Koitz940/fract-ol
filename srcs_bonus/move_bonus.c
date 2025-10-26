/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   move_bonus.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gcassi-d <gcassi-d@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/26 14:46:44 by gcassi-d          #+#    #+#             */
/*   Updated: 2025/10/26 19:32:51 by gcassi-d         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/fractal_bonus.h"

static t_complex	choose_fractal(t_fractal *fractal, int keycode)
{
	t_complex	comp;
	t_ftype		move;

	comp.re = 0.0;
	comp.im = 0.0;
	move = MOVE_RATE * fractal->length / LENGTH;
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

void	move_fractal(t_fractal *fractal, int keycode)
{
	comp_sum_assign(&fractal->corner, choose_fractal(fractal, keycode));
	restart_plane_fractal(fractal, fractal->plane);
}
