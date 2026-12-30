/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   create_simulation.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mabrugge <mabrugge@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/28 16:01:41 by mabrugge          #+#    #+#             */
/*   Updated: 2026/12/29 11:11:05 by mabrugge         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "header.h"


int	run_simulation(t_sim *sim)
{
	int	i;
	int	n;

	if (!start_threads(sim))
	{
		cleanup_sim(sim);
		return (0);
	}
	pthread_join(sim->monitor_tid, NULL);
	n = sim->config_file.number_of_coders;
	i = 0;
	while (i < n)
	{
		pthread_join(sim->coders[i].tid, NULL);
		i++;
	}
	cleanup_sim(sim);
	return (1);
}


int	main(int argc, char **argv)
{
	t_config	config;
	t_sim		sim;

	if (argc != 9)
		return (1);
	if (!parse_config(argv, &config))
		return (1);
	if (!sim_init(&sim, &config))
		return (1);
	if (!init_dongles(&sim))
		return (cleanup_sim(&sim), 1);
	if (!init_coders(&sim))
		return (cleanup_sim(&sim), 1);
	if (!run_simulation(&sim))
		return (1);
	return (0);
}