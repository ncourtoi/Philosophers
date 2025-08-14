/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   error.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncourtoi <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/12/28 13:36:29 by ncourtoi          #+#    #+#             */
/*   Updated: 2023/12/28 13:36:30 by ncourtoi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../philo.h"

void	ft_print_error(char *src)
{
	int	i;

	i = -1;
	while (src[++i])
		write(2, &src[i], 1);
}

int	print_error_message(int error_code)
{
	if (error_code == ERR_MALLOC)
		ft_print_error(MSG_MALLOC);
	else if (error_code == ERR_MANY_ARG)
		ft_print_error(MSG_MANY_ARG);
	else if (error_code == ERR_ARG)
		ft_print_error(MSG_ARG);
	else if (error_code == ERR_ARG_NEG)
		ft_print_error(MSG_ARG_NEG);
	else if (error_code == ERR_ARG_INT)
		ft_print_error(MSG_ARG_INT);
	else if (error_code == ERR_ARG_NUMBER)
		ft_print_error(MSG_ARG_NUMBER);
	else if (error_code == ERR_GETTIME)
		ft_print_error(MSG_GETTIME);
	else if (error_code == ERR_MUTEX)
		ft_print_error(MSG_MUTEX);
	else if (error_code == ERR_PTHREAD)
		ft_print_error(MSG_PTHREAD);
	return (1);
}
