/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eamaral- <eamaral-@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 18:37:30 by eamaral-          #+#    #+#             */
/*   Updated: 2026/12/17 18:37:36 by eamaral-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static void	init_coders(t_sim *sim)
{
	int	i;

	i = 0;
	while (i < sim->config.number_of_coders)
	{
		sim->resources.coders[i].id = i + 1;
		sim->resources.coders[i].sim = sim;
		i++;
	}
}

void	assign_dongles(t_sim *sim)
{
	int	i;
	int	left;
	int	right;

	i = 0;
	while (i < sim->config.number_of_coders)
	{
		left = i;
		right = (i + 1) % sim->config.number_of_coders;
		sim->resources.coders[i].dongles.first
			= &sim->resources.dongles[left];
		sim->resources.coders[i].dongles.second
			= &sim->resources.dongles[right];
		if (right < left)
		{
			sim->resources.coders[i].dongles.first
				= &sim->resources.dongles[right];
			sim->resources.coders[i].dongles.second
				= &sim->resources.dongles[left];
		}
		if (sim->config.number_of_coders == 1)
			sim->resources.coders[i].dongles.second = NULL;
		i++;
	}
}

void	init_deadlines(t_sim *sim)
{
	int	i;

	i = 0;
	while (i < sim->config.number_of_coders)
	{
		sim->resources.coders[i].progress.last_compile_start
			= sim->runtime.start_time;
		i++;
	}
}

static t_error	init_scheduler(t_sim *sim)
{
	if (pthread_mutex_init(&sim->sync.scheduler_mutex, NULL) != 0)
		return (MUTEX_SCHEDULER_ERROR);
	sim->sync.scheduler_mutex_initialized = 1;
	if (pthread_cond_init(&sim->sync.scheduler_cond, NULL) != 0)
		return (COND_SCHEDULER_ERROR);
	sim->sync.scheduler_cond_initialized = 1;
	return (NO_ERROR);
}

t_error	init_sim(t_sim *sim)
{
	t_error	err;

	if (pthread_mutex_init(&sim->sync.log_mutex, NULL) != 0)
		return (MUTEX_LOG_ERROR);
	sim->sync.log_inited = 1;
	if (pthread_mutex_init(&sim->sync.state_mutex, NULL) != 0)
		return (MUTEX_STATE_ERROR);
	sim->sync.state_inited = 1;
	err = init_scheduler(sim);
	if (err != NO_ERROR)
		return (err);
	sim->resources.coders = malloc(sizeof(t_coder)
			* sim->config.number_of_coders);
	if (!sim->resources.coders)
		return (MALLOC_CODERS_ERROR);
	memset(sim->resources.coders, 0, sizeof(t_coder)
		* sim->config.number_of_coders);
	init_coders(sim);
	err = init_dongles(sim);
	if (err == NO_ERROR)
		assign_dongles(sim);
	return (err);
}
