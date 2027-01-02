/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   create_coders.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: manoa <manoa@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/28 16:39:20 by mabrugge          #+#    #+#             */
/*   Updated: 2027/01/02 16:19:33 by manoa            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "header.h"

int	init_dongles(t_sim *sim)
{
	int	n;
	int	i;

	n = sim->config_file.number_of_coders;
	sim->dongles = malloc(sizeof(t_dongle) * n);
	if (!sim->dongles)
		return (0);
	i = 0;
	while (i < n)
	{
		sim->dongles[i].id = i;
		sim->dongles[i].taken = 0;
		sim->dongles[i].cooldown_until = 0;
		if (pthread_mutex_init(&sim->dongles[i].mutex, NULL) != 0)
		{
			destroy_dongles_partial(sim->dongles, i);
			free(sim->dongles);
			sim->dongles = NULL;
			return (0);
		}
		i++;
	}
	return (1);
}

int	init_one_coder(t_sim *sim, int i, int n)
{
	t_coder	*coder;

	coder = &sim->coders[i];
	coder->id = i + 1;
	coder->tid = 0;
	coder->left = &sim->dongles[i];
	coder->right = &sim->dongles[(i + 1) % n];
	coder->last_compile_start = sim->start_time;
	coder->arrival_seq = 0;
	coder->compiles_done = 0;
	coder->sim = sim;
	if (pthread_mutex_init(&coder->state_mutex, NULL) != 0)
		return (0);
	return (1);
}

int	init_coders(t_sim *sim)
{
	int	n;
	int	i;

	n = sim->config_file.number_of_coders;
	sim->coders = malloc(sizeof(t_coder) * n);
	if (!sim->coders)
		return (0);
	i = 0;
	while (i < n)
	{
		if (!init_one_coder(sim, i, n))
		{
			destroy_coders_partial(sim->coders, i);
			free(sim->coders);
			sim->coders = NULL;
			return (0);
		}
		i++;
	}
	return (1);
}
