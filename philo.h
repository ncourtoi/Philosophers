/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncourtoi <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/12/28 13:37:22 by ncourtoi          #+#    #+#             */
/*   Updated: 2023/12/28 13:37:23 by ncourtoi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PHILO_H
# define PHILO_H

# define ERR_MALLOC 1
# define MSG_MALLOC "ERROR :\nMalloc failed to allocate memory.\n"
# define ERR_MANY_ARG 2
# define MSG_MANY_ARG "ERROR :\nIt takes 4 or 5 arguments\n"
# define ERR_ARG 3
# define MSG_ARG "ERROR :\nARG are not good\n"
# define ERR_ARG_NEG 4
# define MSG_ARG_NEG "ERROR :\nOnly numbers greater than 0 are accepted\n"
# define ERR_ARG_INT 5
# define MSG_ARG_INT "ERROR :\nArguments must fit inside an int\n"
# define ERR_ARG_NUMBER 6
# define MSG_ARG_NUMBER "ERROR :\nArguments must only contain numbers\n"
# define ERR_GETTIME 7
# define MSG_GETTIME "ERROR :\nGettimeofday failed\n"
# define ERR_MUTEX 8
# define MSG_MUTEX "ERROR :\nMutex failed\n"
# define ERR_PTHREAD 9
# define MSG_PTHREAD "ERROR :\nStart pthread failed\n"

# include <pthread.h>
# include <stdint.h>
# include <stdio.h>
# include <stdlib.h>
# include <sys/time.h>
# include <unistd.h>

typedef struct s_info
{
	long			nb_philo;
	long			time_die;
	long			time_eat;
	long			time_sleep;
	long			nb_time_eat;

	struct timeval	start_time;
	pthread_mutex_t	print;
	int				running;
	pthread_mutex_t	run;
}					t_info;

typedef struct s_philo
{
	int				nb_eat;
	int				id;
	struct s_info	*inf;
	struct timeval	time_last_eat;
	pthread_mutex_t	time;
	pthread_mutex_t	fork;
	pthread_mutex_t	*fork_right;
	pthread_t		tid;
	struct s_philo	*next;
}					t_philo;

int			print_error_message(int error_code);
int			ft_error_get_time(t_philo *philo);
int			ft_leave_philo(t_philo *philo, t_info *info);
int			ft_leave_philo_malloc(t_philo *philo, t_info *info);
int			ft_leave_philo_mutex(t_philo *philo, t_info *info);
int			ft_leave_mutex_time(t_philo **philo, t_info **info, int i);
int			ft_leave_create(t_philo **philo, t_info **info, int i);
int			ft_strlen(char *chaine);
int			ft_solo(t_info *info);
int			ft_init_arg(t_info *info, int ac, char **av);
int			ft_init_philo(t_info **info, t_philo **philo);
int			verif_run(t_philo *philo);
void		*thread_routine(void *temp);
void		ft_print(t_philo *philo, char *chaine);
long		get_time(struct timeval start_time);
long int	ft_atol(const char *nptr);

#endif
