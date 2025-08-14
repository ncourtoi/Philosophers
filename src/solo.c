/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   solo.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncourtoi <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/12/28 13:37:42 by ncourtoi          #+#    #+#             */
/*   Updated: 2023/12/28 13:37:43 by ncourtoi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../philo.h"

void	*thread_solo_routine(void *temp)
{
	t_philo	*philo;

	philo = (t_philo *)temp;
	pthread_mutex_lock(&philo->fork);
	printf("0 1 has taken a fork left\n");
	usleep(philo->inf->time_die * 1000);
	printf("%ld 1 die\n", philo->inf->time_die + 1);
	pthread_mutex_unlock(&philo->fork);
	return (NULL);
}

int	ft_solo(t_info *info)
{
	t_philo	*temp;

	temp = malloc(sizeof(t_philo) * 1);
	if (!temp)
	{
		free(info);
		return (print_error_message(ERR_MALLOC));
	}
	temp->inf = info;
	if (pthread_mutex_init(&temp->fork, NULL) == 0)
	{
		if (pthread_create(&temp->tid, NULL, thread_solo_routine,
				(void *)temp) == 0)
			pthread_join(temp->tid, NULL);
		else
			print_error_message(ERR_PTHREAD);
		pthread_mutex_destroy(&temp->fork);
	}
	else
		print_error_message(ERR_MUTEX);
	free(info);
	free(temp);
	return (0);
}
