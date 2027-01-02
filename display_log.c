/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   display_log.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: manoa <manoa@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/30 11:26:38 by mabrugge          #+#    #+#             */
/*   Updated: 2027/01/02 16:21:17 by manoa            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "header.h"

void	log_event(t_sim *sim, int coder_id, const char *msg)
{
	long	now;

	pthread_mutex_lock(&sim->log_mutex);
	if (!is_stopped(sim))
	{
		now = get_time_ms() - sim->start_time;
		printf("%ld %d %s\n", now, coder_id, msg);
	}
	pthread_mutex_unlock(&sim->log_mutex);
}

void	log_burnout(t_sim *sim, int coder_id)
{
	pthread_mutex_lock(&sim->log_mutex);
	printf("%ld %d burned out\n", get_time_ms() - sim->start_time, coder_id);
	pthread_mutex_lock(&sim->state_mutex);
	sim->stop = 1;
	pthread_mutex_unlock(&sim->state_mutex);
	pthread_mutex_unlock(&sim->log_mutex);
}

int	check_any_burnout(t_sim *sim)
{
	int		i;
	long	last;

	i = 0;
	while (i < sim->config_file.number_of_coders)
	{
		pthread_mutex_lock(&sim->coders[i].state_mutex);
		last = sim->coders[i].last_compile_start;
		pthread_mutex_unlock(&sim->coders[i].state_mutex);
		if ((get_time_ms() - last) >= sim->config_file.time_to_burnout)
		{
			log_burnout(sim, sim->coders[i].id);
			return (1);
		}
		i++;
	}
	return (0);
}
