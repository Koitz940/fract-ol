/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main_bonus.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gcassi-d <gcassi-d@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/22 10:47:36 by gcassi-d          #+#    #+#             */
/*   Updated: 2025/10/26 19:34:49 by gcassi-d         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/fractal_bonus.h"

int	main(int ac, char **av)
{
	if (is_not_valid(ac, av))
	{
		display_options();
		return (0);
	}
	start(ac, av[1][0], av);
}
