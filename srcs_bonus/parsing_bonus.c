/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing_bonus.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gcassi-d <gcassi-d@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/22 10:48:07 by gcassi-d          #+#    #+#             */
/*   Updated: 2025/10/26 20:02:03 by gcassi-d         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/fractal_bonus.h"

static t_ftype	ft_atod(char *str)
{
	t_ftype	result;
	int		i;
	int		dec_start;
	t_ftype	sign;
	t_ftype	decimal;

	i = 0;
	result = 0.0;
	sign = 1.0;
	if (str[i] == '-' || str[i] == '+')
	{
		if (str[i] == '-')
			sign = -1.0;
		i++;
	}
	while (str[i] != '.' && str[i])
		result = 10.0 * result + (t_ftype)(str[i++] - '0');
	decimal = 0.0;
	dec_start = i;
	while (str[i])
		i++;
	while (dec_start < --i)
		decimal = decimal / 10.0 + (t_ftype)(str[i] - '0');
	return (sign * (result + decimal / 10.0));
}

void	display_options(void)
{
	write(1, "Mandelbrot, Julia and Mandelbrot cousins are available\n\n", 56);
	write(1, "Mandelbrot parametres: 'M'.\n", 29);
	write(1, "Julia parametres: 'J' 'Re (float)' 'Im (float)'.\n", 50);
	write(1, "Mandelbrot Cousins parametres: 'M' 'Re (float)' \
'Im (float)'.\n\n", 63);
	write(1, "For writen numbers, plz do not overflow \
DBL_MAX or underflow -DBL_MAX\n", 70);
	write(1, "for reference, DBL_MAX = 1.7976931348623157e+308", 48);
}

static int	non_valid_float(char *str)
{
	int	i;
	int	point_count;

	i = 0;
	point_count = 0;
	if (str[i] == '+' || str[i] == '-')
		i++;
	while (str[i])
	{
		if (!(('0' <= str[i] && '9' >= str[i]) || str[i] == '.'))
			return (1);
		if (str[i] == '.')
			point_count++;
		i++;
	}
	return (point_count >= 2);
}

int	is_not_valid(int ac, char **av)
{
	if (ac != 2 && ac != 4)
		return (1);
	else if (ac == 2)
		return (av[1][0] != 'M' || av[1][1]);
	if ((av[1][0] != 'J' && av[1][0] != 'M') || av[1][1])
		return (1);
	return (non_valid_float(av[2]) || non_valid_float(av[3]));

}

void	start(int ac, int type, char **av)
{
	t_ftype		temp1;
	t_ftype		temp2;
	t_complex	c;
	int			mode;

	if (ac == 2)
	{
		c.re = 0.0;
		c.im = 0.0;
		fractal(1, c);
	}
	else if (type == 'M' || type == 'J')
	{
		mode = into_mode(type);
		temp1 = ft_atod(av[2]);
		temp2 = ft_atod(av[3]);
		c.re = temp1;
		c.im = temp2;
		if (temp1 != INFINITY && temp2 != INFINITY)
			fractal(mode, c);
		else
			display_options();
	}
/* 	else
		parse_newton(av); */
}
