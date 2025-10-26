/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils_bonus.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gcassi-d <gcassi-d@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/25 18:25:10 by gcassi-d          #+#    #+#             */
/*   Updated: 2025/10/26 19:37:28 by gcassi-d         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/fractal_bonus.h"

t_ftype	max(t_ftype a, t_ftype b)
{
	if (b > a)
		return (b);
	return (a);
}

int	free_fractal(t_fractal *fractal)
{
	if (fractal->plane)
		free(fractal->plane);
	if (fractal->img)
		mlx_destroy_image(fractal->mlx, fractal->img);
	if (fractal->window)
	{
		mlx_destroy_window(fractal->mlx, fractal->window);
	}
	if (fractal->mlx)
	{
		mlx_destroy_display(fractal->mlx);
		free(fractal->mlx);
	}
	exit(EXIT_SUCCESS);
}

int	into_mode(int type)
{
	if (type == 'J')
		return (2);
	else if (type == 'M')
		return (1);
	return (0);
}
