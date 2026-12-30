/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dongles.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mabrugge <mabrugge@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/30 11:52:50 by mabrugge          #+#    #+#             */
/*   Updated: 2026/12/30 12:47:34 by mabrugge         ###   ########.fr       */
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
	if (coder->left == coder->right) // cas ou il y a seul coder
		return (0);
	if (!dongle_is_free(coder->left) || !dongle_is_free(coder->right))
		return (0);
	take_dongle(coder, coder->left);
	take_dongle(coder, coder->right);
	return (1);
}

put_dongle(t_coder *coder, t_dongle *dongle)
{
    pthread_mutex_lock(&dongle->mutex);
    dongle->taken = 0;
    dongle->cooldown_until = get_time_ms() + + coder->sim->config_file.dongle_cooldown;;
    pthread_mutex_unlock(&dongle->mutex);
}