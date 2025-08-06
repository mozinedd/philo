/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pars.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mozinedd <mozinedd@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/25 16:02:33 by mozinedd          #+#    #+#             */
/*   Updated: 2025/07/30 16:24:43 by mozinedd         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

// 

long	ft_atoi(const char *str)
{
	int		i;
	int		s;
	long	r;

	(1) && (i = 0, s = 1, r = 0);
	while (str[i] == ' ' || (str[i] >= 9 && str[i] <= 13))
		i++;
	if (str[i] == '-' || str[i] == '+')
	{
		if (str[i] == '-')
			s *= -1;
		i++;
	}
	while (str[i] && str[i] >= '0' && str[i] <= '9')
	{
		r = r * 10 + (str[i] - '0');
		if (r > 2147483647)
			return (-1);
		i++;
	}
	return ((s * r));
}

int	check_isdigit(char *str)
{
	int i;

	i = 0;
	if (str[i] == '+')
		i++;
	while (str[i])
	{
		if (str[i] >= '0' && str[i] <= '9')
			i++;
		else
			return (0);
	}
	return (1);
}

int arg_in_limits(char *str)
{
	long nbr;

	if (!str)
		return (0);
	nbr = ft_atoi(str);
	if (nbr > INT_MAX || nbr < INT_MIN || nbr <= 0)
		return (0);
	return (1);
}

int	check_arg_parse(int ac, char **av)
{
	int	arg;
	
	arg = 1;
	while (arg < ac)
	{
		if (!check_isdigit(av[arg]) || !arg_in_limits(av[arg]))
			return (0);
		arg++;
	}
	return (1);
}
