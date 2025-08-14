/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncourtoi <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/12/28 13:36:41 by ncourtoi          #+#    #+#             */
/*   Updated: 2023/12/28 13:36:42 by ncourtoi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../philo.h"

int	ft_verif_arg(int ac, char **av)
{
	int	i;
	int	j;

	i = 0;
	while (++i < ac)
	{
		j = 0;
		if (av[i][0] == '-')
			return (print_error_message(ERR_ARG_NEG));
		while (av[i][j] == '0')
			j++;
		if (av[i][j] == '\0')
			return (print_error_message(ERR_ARG));
		if (ft_strlen(av[i] + j) > 10)
			return (print_error_message(ERR_ARG_INT));
		while (av[i][j] >= '0' && av[i][j] <= '9' && av[i][j])
			j++;
		if (av[i][j] != '\0')
			return (print_error_message(ERR_ARG_NUMBER));
	}
	return (0);
}

int	ft_init_arg(t_info *info, int ac, char **av)
{
	if (ac != 5 && ac != 6)
		return (print_error_message(ERR_MANY_ARG));
	if (ft_verif_arg(ac, av) == 1)
		return (1);
	info->nb_philo = ft_atol(av[1]);
	info->time_die = ft_atol(av[2]);
	info->time_eat = ft_atol(av[3]);
	info->time_sleep = ft_atol(av[4]);
	if (ac == 6)
		info->nb_time_eat = ft_atol(av[5]);
	else
		info->nb_time_eat = -1;
	if (info->nb_philo > 2147483647 || info->time_die > 2147483647
		|| info->time_eat > 2147483647 || info->time_sleep > 2147483647
		|| info->nb_time_eat > 2147483647)
		return (print_error_message(ERR_ARG_INT));
	return (0);
}
