/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   helpers_function.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: manoa <manoa@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/29 11:14:38 by mabrugge          #+#    #+#             */
/*   Updated: 2027/01/02 16:31:53 by manoa            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "header.h"

long	get_time_ms(void)
{
	struct timeval	tv;

	gettimeofday(&tv, NULL);
	return (tv.tv_sec * 1000L + tv.tv_usec / 1000L);
}

int	is_stopped(t_sim *sim)
{
	int	stopped;

	pthread_mutex_lock(&sim->state_mutex);
	stopped = sim->stop;
	pthread_mutex_unlock(&sim->state_mutex);
	return (stopped);
}

void	set_stop_and_broadcast(t_sim *sim)
{
	pthread_mutex_lock(&sim->state_mutex);
	sim->stop = 1;
	pthread_mutex_unlock(&sim->state_mutex);
	pthread_mutex_lock(&sim->queue_mutex);
	pthread_cond_broadcast(&sim->cond);
	pthread_mutex_unlock(&sim->queue_mutex);
}

int	check_all_done(t_sim *sim)
{
	int	i;

	i = 0;
	while (i < sim->config_file.number_of_coders)
	{
		if (get_compiles_done(&sim->coders[i])
			< sim->config_file.number_of_compiles_required)
			return (0);
		i++;
	}
	return (1);
}
