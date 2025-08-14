/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   leave.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncourtoi <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/12/28 13:37:03 by ncourtoi          #+#    #+#             */
/*   Updated: 2023/12/28 13:37:04 by ncourtoi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../philo.h"

int	ft_leave_philo(t_philo *philo, t_info *info)
{
	t_philo	*temp;

	temp = philo;
	while (temp != NULL)
	{
		pthread_mutex_destroy(&philo->fork);
		philo = philo->next;
		free(temp);
		temp = philo;
	}
	pthread_mutex_destroy(&info->run);
	free(info);
	return (0);
}

int	ft_leave_philo_malloc(t_philo *philo, t_info *info)
{
	t_philo	*temp;

	temp = philo;
	while (temp != NULL)
	{
		pthread_mutex_destroy(&philo->fork);
		philo = philo->next;
		free(temp);
		temp = philo;
	}
	pthread_mutex_destroy(&info->run);
	free(info);
	return (print_error_message(ERR_MALLOC));
}

int	ft_leave_philo_mutex(t_philo *philo, t_info *info)
{
	t_philo	*temp;

	temp = philo;
	while (temp != NULL)
	{
		pthread_mutex_destroy(&philo->fork);
		philo = philo->next;
		free(temp);
		temp = philo;
	}
	pthread_mutex_destroy(&info->run);
	free(info);
	return (print_error_message(ERR_MUTEX));
}

int	ft_leave_mutex_time(t_philo **philo, t_info **info, int i)
{
	t_philo	*temp;
	int		j;

	j = 0;
	temp = *philo;
	while (temp != NULL && j < i)
	{
		pthread_mutex_destroy(&temp->time);
		temp = temp->next;
		j++;
	}
	pthread_mutex_destroy(&(*info)->print);
	ft_leave_philo(*philo, *info);
	return (print_error_message(ERR_MUTEX));
}

int	ft_leave_create(t_philo **philo, t_info **info, int i)
{
	t_philo	*temp;
	int		j;

	j = 0;
	temp = *philo;
	pthread_mutex_lock(&(*info)->run);
	(*info)->running = -1;
	pthread_mutex_unlock(&(*info)->run);
	while (temp != NULL && j < i)
	{
		pthread_join(temp->tid, NULL);
		temp = temp->next;
		j++;
	}
	temp = *philo;
	while (temp != NULL)
	{
		pthread_mutex_destroy(&temp->time);
		temp = temp->next;
	}
	pthread_mutex_destroy(&(*info)->print);
	return (ft_leave_philo(*philo, *info));
}
