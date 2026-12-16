/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eamaral- <eamaral-@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/11 18:52:26 by eamaral-          #+#    #+#             */
/*   Updated: 2026/12/15 14:00:16 by eamaral-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static void	init_coders(t_sim *sim)
{
	int	i;

	i = 0;
	while (i < sim->number_of_coders)
	{
		sim->coders[i].id = i + 1;
		sim->coders[i].sim = sim;
		i++;
	}
}

void	assign_dongles(t_sim *sim)
{
	int	i;
	int	left;
	int	right;

	i = 0;
	while (i < sim->number_of_coders)
	{
		left = i;
		right = (i + 1) % sim->number_of_coders;
		sim->coders[i].first_dongle = &sim->dongles[left];
		sim->coders[i].second_dongle = &sim->dongles[right];
		if (right < left)
		{
			sim->coders[i].first_dongle = &sim->dongles[right];
			sim->coders[i].second_dongle = &sim->dongles[left];
		}
		if (sim->number_of_coders == 1)
			sim->coders[i].second_dongle = NULL;
		i++;
	}
}

void	init_deadlines(t_sim *sim)
{
	int	i;

	i = 0;
	while (i < sim->number_of_coders)
	{
		sim->coders[i].last_compile_start = sim->start_time;
		i++;
	}
}

t_error	init_sim(t_sim *sim)
{
	t_error	err;

	if (pthread_mutex_init(&sim->log_mutex, NULL) != 0)
		return (MUTEX_ERROR);
	sim->log_inited = 1;
	if (pthread_mutex_init(&sim->state_mutex, NULL) != 0)
		return (MUTEX_ERROR);
	sim->state_inited = 1;
	sim->coders = malloc(sizeof(t_coder) * sim->number_of_coders);
	if (!sim->coders)
		return (MALLOC_ERROR);
	memset(sim->coders, 0, sizeof(t_coder) * sim->number_of_coders);
	init_coders(sim);
	err = init_dongles(sim);
	if (err == NO_ERROR)
		assign_dongles(sim);
	return (err);
}
