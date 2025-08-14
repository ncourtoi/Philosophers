/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncourtoi <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/12/28 13:37:14 by ncourtoi          #+#    #+#             */
/*   Updated: 2023/12/28 13:37:14 by ncourtoi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../philo.h"

int	ft_leave(t_philo *philo, t_info *info)
{
	t_philo	*temp;

	temp = philo;
	while (temp != NULL)
	{
		pthread_join(temp->tid, NULL);
		pthread_mutex_destroy(&temp->time);
		temp = temp->next;
	}
	temp = philo;
	while (temp != NULL)
	{
		pthread_mutex_destroy(&philo->fork);
		philo = philo->next;
		free(temp);
		temp = philo;
	}
	pthread_mutex_destroy(&info->print);
	pthread_mutex_destroy(&info->run);
	free(info);
	return (0);
}

int	ft_verif(t_philo *philo, t_info *info)
{
	t_philo	*temp;

	temp = philo;
	while (1)
	{
		pthread_mutex_lock(&temp->time);
		if (get_time(temp->time_last_eat) > temp->inf->time_die)
		{
			pthread_mutex_lock(&philo->inf->print);
			pthread_mutex_lock(&philo->inf->run);
			if (info->running != -1)
				printf("%ld %d died\n", get_time(temp->inf->start_time),
					temp->id);
			info->running = -1;
			pthread_mutex_unlock(&philo->inf->run);
			pthread_mutex_unlock(&philo->inf->print);
			pthread_mutex_unlock(&temp->time);
			return (ft_leave(philo, info));
		}
		pthread_mutex_unlock(&temp->time);
		if (temp->next == NULL)
			temp = philo;
		else
			temp = temp->next;
	}
}

int	main(int ac, char **av)
{
	t_info	*info;
	t_philo	*philo;

	philo = NULL;
	info = malloc(sizeof(t_info));
	if (!info)
		return (print_error_message(ERR_MALLOC));
	if (ft_init_arg(info, ac, av) != 0)
	{
		free(info);
		return (1);
	}
	info->running = 0;
	if (info->nb_philo == 1)
		return (ft_solo(info));
	if (pthread_mutex_init(&info->run, NULL) != 0)
	{
		free(info);
		return (print_error_message(ERR_MUTEX));
	}
	if (ft_init_philo(&info, &philo) == 1)
		return (1);
	return (ft_verif(philo, info));
}
