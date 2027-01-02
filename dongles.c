/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dongles.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: manoa <manoa@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/30 11:52:50 by mabrugge          #+#    #+#             */
/*   Updated: 2027/01/02 16:24:10 by manoa            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "header.h"

int	dongle_is_free(t_dongle *dongle)
{
	int	is_free;

	pthread_mutex_lock(&dongle->mutex);
	is_free = (!dongle->taken && get_time_ms() >= dongle->cooldown_until);
	pthread_mutex_unlock(&dongle->mutex);
	return (is_free);
}

void	take_dongle(t_coder *coder, t_dongle *dongle)
{
	pthread_mutex_lock(&dongle->mutex);
	dongle->taken = 1;
	pthread_mutex_unlock(&dongle->mutex);
	log_event(coder->sim, coder->id, "has taken a dongle");
}

int	try_lock_dongles(t_coder *coder)
{
	if (coder->left == coder->right)
		return (0);
	if (!dongle_is_free(coder->left) || !dongle_is_free(coder->right))
		return (0);
	take_dongle(coder, coder->left);
	take_dongle(coder, coder->right);
	return (1);
}

void	put_dongle(t_coder *coder, t_dongle *dongle)
{
	pthread_mutex_lock(&dongle->mutex);
	dongle->taken = 0;
	dongle->cooldown_until = get_time_ms()
		+ coder->sim->config_file.dongle_cooldown;
}

void	release_dongles(t_coder *coder)
{
	put_dongle(coder, coder->left);
	put_dongle(coder, coder->right);
	pthread_mutex_lock(&coder->sim->queue_mutex);
	pthread_cond_broadcast(&coder->sim->cond);
	pthread_mutex_unlock(&coder->sim->queue_mutex);
}
