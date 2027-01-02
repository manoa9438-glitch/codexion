/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   coder_routine.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: manoa <manoa@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/29 10:14:36 by mabrugge          #+#    #+#             */
/*   Updated: 2027/01/02 16:18:47 by manoa            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "header.h"

int	get_compiles_done(t_coder *coder)
{
	int	done;

	pthread_mutex_lock(&coder->state_mutex);
	done = coder->compiles_done;
	pthread_mutex_unlock(&coder->state_mutex);
	return (done);
}

int	wait_for_my_turn(t_coder *coder)
{
	t_sim	*sim;

	sim = coder->sim;
	pthread_mutex_lock(&sim->queue_mutex);
	heap_push(sim->heap, coder);
	while (1)
	{
		if (is_stopped(sim))
		{
			pthread_mutex_unlock(&sim->queue_mutex);
			return (0);
		}
		if (heap_peek(sim->heap) == coder && try_lock_dongles(coder))
		{
			heap_pop(sim->heap);
			pthread_mutex_unlock(&sim->queue_mutex);
			return (1);
		}
		wait_cond_slice(sim, &sim->queue_mutex);
	}
}

void	wait_cond_slice(t_sim *sim, pthread_mutex_t *mutex)
{
	struct timespec	ts;
	long			wake_up;

	wake_up = get_time_ms() + 1;
	ts.tv_sec = wake_up / 1000;
	ts.tv_nsec = (wake_up % 1000) * 1000000;
	pthread_cond_timedwait(&sim->cond, mutex, &ts);
}

void	*coder_routine(void *arg)
{
	t_coder	*coder;
	t_sim	*sim;

	coder = (t_coder *)arg;
	sim = coder->sim;
	while (!is_stopped(sim))
	{
		if (!wait_for_my_turn(coder))
			break ;
		compile_step(coder);
		release_dongles(coder);
		debug_step(coder);
		refactor_step(coder);
	}
	return (NULL);
}
