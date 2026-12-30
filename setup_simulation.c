/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   setup_simulation.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mabrugge <mabrugge@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/28 15:56:06 by mabrugge          #+#    #+#             */
/*   Updated: 2026/12/30 11:08:08 by mabrugge         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "header.h"

//initie le time de chaque mutex et check si tout a etais cree
int	init_sync_primitives(t_sim *sim)
{
	if (pthread_mutex_init(&sim->queue_mutex, NULL) != 0)
		return (0);
	if (pthread_mutex_init(&sim->state_mutex, NULL) != 0)
	{
		pthread_mutex_destroy(&sim->queue_mutex);
		return (0);
	}
	if (pthread_mutex_init(&sim->log_mutex, NULL) != 0)
	{
		pthread_mutex_destroy(&sim->state_mutex);
		pthread_mutex_destroy(&sim->queue_mutex);
		return (0);
	}
	if (pthread_cond_init(&sim->cond, NULL) != 0)
	{
		pthread_mutex_destroy(&sim->log_mutex);
		pthread_mutex_destroy(&sim->state_mutex);
		pthread_mutex_destroy(&sim->queue_mutex);
		return (0);
	}
	return (1);
}


int	sim_init(t_sim *sim, t_config *config_file)
{
	int	is_edf;

	if (!sim || !config_file)
		return (0);
	memset(sim, 0, sizeof(t_sim));
	sim->config_file = *config_file;
	sim->start_time = get_time_ms();
	sim->stop = 0;
	if (!init_sync_primitives(sim))
		return (0);
	is_edf = (strcmp(config_file->scheduler, "edf") == 0);
	sim->heap = heap_init(config_file->number_of_coders, is_edf);
	if (!sim->heap)
	{
		destroy_sync_primitives(sim);
		return (0);
	}
	return (1);
}


void	join_coders(t_sim *sim, int count)
{
	int	i;

	i = 0;
	while (i < count)
	{
		pthread_join(sim->coders[i].tid, NULL);
		i++;
	}
}

int	start_threads(t_sim *sim)
{
	int	i;

	i = 0;
	while (i < sim->config_file.number_of_coders)
	{
		if (pthread_create(&sim->coders[i].tid, NULL,
				coder_routine, &sim->coders[i]) != 0)
		{
			set_stop_and_broadcast(sim);
			join_coders(sim, i);
			return (0);
		}
		i++;
	}
	if (pthread_create(&sim->monitor_tid, NULL, monitor_routine, sim) != 0)
	{
		set_stop_and_broadcast(sim);
		join_coders(sim, sim->config_file.number_of_coders);
		return (0);
	}
	return (1);
}

void	*monitor_routine(void *arg)
{
	t_sim	*sim;

	sim = (t_sim *)arg;
	while (1)
	{
		if (check_any_burnout(sim) || check_all_done(sim))
		{
			set_stop_and_broadcast(sim);
			break ;
		}
		usleep(500);
	}
	return (NULL);
}