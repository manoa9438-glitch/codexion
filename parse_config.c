/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_config.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: manoa <manoa@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/28 15:54:40 by mabrugge          #+#    #+#             */
/*   Updated: 2027/01/02 16:34:45 by manoa            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "header.h"

int	parse_config(char **argv, t_config *config_file)
{
	if (!parse_pos_int(argv[1], &config_file->number_of_coders, 0))
		return (0);
	if (!parse_pos_int(argv[2], &config_file->time_to_burnout, 1))
		return (0);
	if (!parse_pos_int(argv[3], &config_file->time_to_compile, 1))
		return (0);
	if (!parse_pos_int(argv[4], &config_file->time_to_debug, 1))
		return (0);
	if (!parse_pos_int(argv[5], &config_file->time_to_refactor, 1))
		return (0);
	if (!parse_pos_int(argv[6], &config_file->number_of_compiles_required, 0))
		return (0);
	if (!parse_pos_int(argv[7], &config_file->dongle_cooldown, 1))
		return (0);
	if (strcmp(argv[8], "fifo") != 0 && strcmp(argv[8], "edf") != 0)
		return (0);
	config_file->scheduler = argv[8];
	return (1);
}

int	parse_pos_int(const char *str, int *out, int allow_zero)
{
	long	val;
	int		i;

	if (!str || !str[0])
		return (0);
	val = 0;
	i = 0;
	while (str[i])
	{
		if (str[i] < '0' || str[i] > '9')
			return (0);
		val = val * 10 + (str[i] - '0');
		if (val > INT_MAX)
			return (0);
		i++;
	}
	if (!allow_zero && val == 0)
		return (0);
	*out = (int)val;
	return (1);
}
