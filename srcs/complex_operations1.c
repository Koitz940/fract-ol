/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   complex_operations1.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gcassi-d <gcassi-d@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/22 11:28:08 by gcassi-d          #+#    #+#             */
/*   Updated: 2025/10/26 20:05:51 by gcassi-d         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/fractal.h"

t_complex	comp_sum(t_complex z1, t_complex z2)
{
	t_complex	sum;

	sum.re = z1.re + z2.re;
	sum.im = z1.im + z2.im;
	return (sum);
}

void	comp_sum_assign(t_complex *z1, t_complex z2)
{
	z1->re += z2.re;
	z1->im += z2.im;
}

t_complex	comp_prod(t_complex z1, t_complex z2)
{
	t_complex	prod;

	prod.re = z1.re * z2.re - z1.im * z2.im;
	prod.im = z1.im * z2.re + z1.re * z2.im;
	return (prod);
}

void	comp_prod_assign(t_complex *z1, t_complex *z2)
{
	t_complex	aux;

	aux = comp_prod(*z1, *z2);
	z1->re = aux.re;
	z1->im = aux.im;
}

t_complex	zero(void)
{
	t_complex	zero;

	zero.re = 0.0;
	zero.im = 0.0;
	return (zero);
}
