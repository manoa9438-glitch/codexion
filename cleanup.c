/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cleanup.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mabrugge <mabrugge@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/29 10:41:43 by mabrugge          #+#    #+#             */
/*   Updated: 2026/12/30 11:11:15 by mabrugge         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "header.h"

void	destroy_dongles_partial(t_dongle *dongles, int count)
{
	int	i;

	if (!dongles)
		return ;
	i = 0;
	while (i < count)
	{
		pthread_mutex_destroy(&dongles[i].mutex);
		i++;
	}
}

void	destroy_coders_partial(t_coder *coders, int count)
{
	int	i;

	if (!coders)
		return ;
	i = 0;
	while (i < count)
	{
		pthread_mutex_destroy(&coders[i].state_mutex);
		i++;
	}
}

void	destroy_sync_primitives(t_sim *sim)
{
	pthread_cond_destroy(&sim->cond);
	pthread_mutex_destroy(&sim->log_mutex);
	pthread_mutex_destroy(&sim->state_mutex);
	pthread_mutex_destroy(&sim->queue_mutex);
}

void	cleanup_sim(t_sim *sim)
{
	int n;

	if (!sim)
		return ;
	n = sim->config_file.number_of_coders;
	if (sim->heap && (heap_destroy(sim->heap), sim->heap = NULL, 1));
	if (sim->dongles)
	{
		destroy_dongles_partial(sim->dongles, n);
		free(sim->dongles);
		sim->dongles = NULL;
	}
	if (sim->coders)
	{
		destroy_coders_partial(sim->coders, n);
		free(sim->coders);
		sim->coders = NULL;
	}
	destroy_sync_primitives(sim);
}