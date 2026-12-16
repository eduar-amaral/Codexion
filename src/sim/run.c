/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   run.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eamaral- <eamaral-@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/15 10:17:13 by eamaral-          #+#    #+#             */
/*   Updated: 2026/12/15 16:03:28 by eamaral-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

void	request_stop(t_sim *sim)
{
	int	i;

	pthread_mutex_lock(&sim->state_mutex);
	sim->stop = 1;
	pthread_mutex_unlock(&sim->state_mutex);
	i = 0;
	while (i < sim->dongles_inited)
	{
		pthread_mutex_lock(&sim->dongles[i].mutex);
		pthread_cond_broadcast(&sim->dongles[i].cond);
		pthread_mutex_unlock(&sim->dongles[i].mutex);
		i++;
	}
}

static t_error	create_threads(t_sim *sim, int *created)
{
	t_coder	*c;

	while (*created < sim->number_of_coders)
	{
		c = &sim->coders[*created];
		if (pthread_create(&c->thread, NULL, coder_routine, c) != 0)
			return (THREAD_ERROR);
		(*created)++;
	}
	return (NO_ERROR);
}

static void	join_threads(t_sim *sim, int created)
{
	int	i;

	i = 0;
	while (i < created)
	{
		pthread_join(sim->coders[i].thread, NULL);
		i++;
	}
}

static t_error	start_monitor(t_sim *sim)
{
	if (pthread_create(&sim->monitor_thread, NULL, monitor_routine, sim) != 0)
		return (THREAD_ERROR);
	return (NO_ERROR);
}

t_error	run_simulation(t_sim *sim)
{
	t_error	err;
	int		created;

	created = 0;
	sim->start_time = get_time_in_ms();
	init_deadlines(sim);
	err = start_monitor(sim);
	if (err != NO_ERROR)
		return (err);
	err = create_threads(sim, &created);
	if (err != NO_ERROR)
		request_stop(sim);
	join_threads(sim, created);
	pthread_join(sim->monitor_thread, NULL);
	return (err);
}
