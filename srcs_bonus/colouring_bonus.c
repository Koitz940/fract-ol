/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   colouring_bonus.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gcassi-d <gcassi-d@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/24 21:19:21 by gcassi-d          #+#    #+#             */
/*   Updated: 2025/10/26 19:28:31 by gcassi-d         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/fractal_bonus.h"

static void	paint(t_fractal *fractal, t_point *point, int p)
{
	char	*dst;

	dst = fractal->img_addr + (point->y * fractal->img_length + point->x
			* (fractal->bits_per_pixel / 8));
	*(unsigned int *)dst = p;
}

void	paint_black_fractal(t_fractal *fractal, t_point *point)
{
	char	*dst;

	dst = fractal->img_addr + (point->y * fractal->img_length + point->x
			* (fractal->bits_per_pixel / 8));
	*(unsigned int *)dst = 0;
}

static void	colour_linear(t_fractal *fractal, t_point *point, t_ftype iter)
{
	int		red;
	int		blue;
	int		green;
	t_ftype	p;

	p = 2.0 * PI / 3.0;
	red = (int)floor(255.0
			* ((cos(iter) + CUT0FF) / (2.0 - CUT0FF))) << 16;
	green = (int)floor(255.0
			* ((cos(iter + p) + CUT0FF) / (2.0 - CUT0FF))) << 8;
	blue = (int)floor(255.0
			* (int)((cos(iter + 2.0 * p) + CUT0FF) / (2.0 - CUT0FF)));
	paint(fractal, point, red + blue + green);
}

static void	colour_pow(t_fractal *fractal,
		t_point *point, t_ftype iter, t_ftype mul)
{
	t_ftype	red;
	t_ftype	blue;
	t_ftype	green;
	t_ftype	p;
	int		colour;

	p = 2.0 * PI / 3.0;
	red = (cos(iter) + CUT0FF) / (2.0 - CUT0FF);
	green = (cos(iter + p) + CUT0FF) / (2.0 - CUT0FF);
	blue = (cos(iter + 2.0 * p) + CUT0FF) / (2.0 - CUT0FF);
	red = (int)((1.0 - (1.0 - red) * mul) * 255.0) << 16;
	blue = (int)((1.0 - (1.0 - blue) * mul) * 255.0) << 8;
	green = (int)((1.0 - (1.0 - green) * mul) * 255.0);
	colour = (int)(red + blue + green);
	paint(fractal, point, colour);
}

void	set_colour_fractal(t_fractal *fractal, t_point *point)
{
	int		i;
	t_ftype	mul;

	i = fractal->iter + point->iter;
	if (COLOUR_TYPE == 1)
		colour_linear(fractal, point, (t_ftype)i);
	else if (COLOUR_TYPE == 2)
	{
		mul = (t_ftype)i;
		if (i > BUFFER)
			mul = (t_ftype)i / (t_ftype)(BUFFER - 1);
		i = max(0.0, pow((t_ftype)i, POWER) - pow((t_ftype)BUFFER, POWER));
		colour_pow(fractal, point, (t_ftype)i, mul);
	}
	else if (COLOUR_TYPE == 3)
	{
		mul = log2((t_ftype)i);
		colour_linear(fractal, point, mul);
	}
}
