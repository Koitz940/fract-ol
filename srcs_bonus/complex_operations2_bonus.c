/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   complex_operations2.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gcassi-d <gcassi-d@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/22 11:37:49 by gcassi-d          #+#    #+#             */
/*   Updated: 2025/10/26 18:59:46 by gcassi-d         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/fractal_bonus.h"

t_complex	neg(t_complex z)
{
	t_complex	new;

	new.re = -z.re;
	new.im = -z.im;
	return (new);
}

void	negate(t_complex *z)
{
	z->re = -z->re;
	z->im = -z->im;
}

void	square(t_complex *z)
{
	t_ftype	aux1;
	t_ftype	aux2;

	aux1 = z->re;
	aux2 = z->im;
	z->re = aux1 * aux1 - aux2 * aux2;
	z->im = 2.0 * aux1 * aux2;
}

t_ftype	module(t_complex z)
{
	return (z.re * z.re + z.im * z.im);
}
