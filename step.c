/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   step.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: manoa <manoa@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2027/01/02 16:00:44 by manoa             #+#    #+#             */
/*   Updated: 2027/01/02 16:38:00 by manoa            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "header.h"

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
