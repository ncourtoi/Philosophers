/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   time_print.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncourtoi <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/12/28 13:37:53 by ncourtoi          #+#    #+#             */
/*   Updated: 2023/12/28 13:37:54 by ncourtoi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../philo.h"

int	ft_error_get_time(t_philo *philo)
{
	pthread_mutex_lock(&philo->inf->run);
	print_error_message(ERR_GETTIME);
	philo->time_last_eat.tv_usec += 9999;
	philo->time_last_eat.tv_usec += 9999;
	philo->inf->running = -1;
	pthread_mutex_unlock(&philo->inf->run);
	pthread_mutex_unlock(&philo->time);
	return (0);
}

long	get_time(struct timeval start_time)
{
	static struct timeval	end_time;
	long					seconds;
	long					micro;

	if (gettimeofday(&end_time, NULL) == -1)
	{
		print_error_message(ERR_GETTIME);
		return (99999999);
	}
	seconds = end_time.tv_sec - start_time.tv_sec;
	micro = end_time.tv_usec - start_time.tv_usec;
	return ((seconds * 1000) + (micro / 1000));
}

void	ft_print(t_philo *philo, char *chaine)
{
	pthread_mutex_lock(&philo->inf->print);
	pthread_mutex_lock(&philo->inf->run);
	if (philo->inf->running == 0)
		printf("%ld %d %s", get_time(philo->inf->start_time), philo->id,
			chaine);
	pthread_mutex_unlock(&philo->inf->run);
	pthread_mutex_unlock(&philo->inf->print);
}

int	verif_run(t_philo *philo)
{
	pthread_mutex_lock(&philo->inf->run);
	if (philo->inf->running == -1)
	{
		pthread_mutex_unlock(&philo->inf->run);
		return (1);
	}
	pthread_mutex_unlock(&philo->inf->run);
	return (0);
}
