/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gcassi-d <gcassi-d@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/25 18:25:10 by gcassi-d          #+#    #+#             */
/*   Updated: 2025/10/26 18:29:32 by gcassi-d         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/fractal.h"

t_ftype	max(t_ftype a, t_ftype b)
{
	if (b > a)
		return (b);
	return (a);
}

int	free_mandelbrot(t_mandel *mandel)
{
	if (mandel->plane)
		free(mandel->plane);
	if (mandel->img)
		mlx_destroy_image(mandel->mlx, mandel->img);
	if (mandel->window)
	{
		mlx_destroy_window(mandel->mlx, mandel->window);
	}
	if (mandel->mlx)
	{
		mlx_destroy_display(mandel->mlx);
		free(mandel->mlx);
	}
	exit(EXIT_SUCCESS);
}

int	free_julia(t_julia *julia)
{
	if (julia->plane)
		free(julia->plane);
	if (julia->img)
		mlx_destroy_image(julia->mlx, julia->img);
	if (julia->window)
	{
		mlx_destroy_window(julia->mlx, julia->window);
	}
	if (julia->mlx)
	{
		mlx_destroy_display(julia->mlx);
		free(julia->mlx);
	}
	exit(EXIT_SUCCESS);
}
