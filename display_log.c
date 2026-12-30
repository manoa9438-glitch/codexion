/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   display_log.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mabrugge <mabrugge@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/30 11:26:38 by mabrugge          #+#    #+#             */
/*   Updated: 2026/12/30 11:40:23 by mabrugge         ###   ########.fr       */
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

void	debug_step(t_coder *coder)
{
	log_event(coder->sim, coder->id, "is debugging");
	usleep(coder->sim->config_file.time_to_debug * 1000);
}

void	compile_step(t_coder *coder)
{
	pthread_mutex_lock(&coder->state_mutex);
	coder->last_compile_start = get_time_ms();
	pthread_mutex_unlock(&coder->state_mutex);
	log_event(coder->sim, coder->id, "is compiling");
	usleep(coder->sim->config_file.time_to_compile * 1000);
	pthread_mutex_lock(&coder->state_mutex);
	coder->compiles_done++;
	pthread_mutex_unlock(&coder->state_mutex);
}

void	refactor_step(t_coder *coder)
{
	log_event(coder->sim, coder->id, "is refactoring");
	usleep(coder->sim->config_file.time_to_refactor * 1000);
}