/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   run.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eamaral- <eamaral-@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 19:06:46 by eamaral-          #+#    #+#             */
/*   Updated: 2026/12/17 19:06:51 by eamaral-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

void	request_stop(t_sim *sim)
{
	pthread_mutex_lock(&sim->sync.log_mutex);
	pthread_mutex_lock(&sim->sync.state_mutex);
	sim->runtime.stop = 1;
	pthread_mutex_unlock(&sim->sync.state_mutex);
	pthread_mutex_unlock(&sim->sync.log_mutex);
	pthread_mutex_lock(&sim->sync.scheduler_mutex);
	pthread_cond_broadcast(&sim->sync.scheduler_cond);
	pthread_mutex_unlock(&sim->sync.scheduler_mutex);
}

static t_error	create_threads(t_sim *sim, int *created)
{
	t_coder	*c;

	while (*created < sim->config.number_of_coders)
	{
		c = &sim->resources.coders[*created];
		if (pthread_create(&c->thread, NULL, coder_routine, c) != 0)
			return (THREAD_CODER_ERROR);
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
		pthread_join(sim->resources.coders[i].thread, NULL);
		i++;
	}
}

static t_error	start_monitor(t_sim *sim)
{
	if (pthread_create(&sim->threads.monitor, NULL,
			monitor_routine, sim) != 0)
		return (THREAD_MONITOR_ERROR);
	return (NO_ERROR);
}

t_error	run_simulation(t_sim *sim)
{
	t_error	err;
	int		created;

	created = 0;
	sim->runtime.start_time = get_time_in_ms();
	init_deadlines(sim);
	err = start_monitor(sim);
	if (err != NO_ERROR)
		return (err);
	err = create_threads(sim, &created);
	if (err != NO_ERROR)
		request_stop(sim);
	join_threads(sim, created);
	pthread_join(sim->threads.monitor, NULL);
	pthread_mutex_lock(&sim->sync.state_mutex);
	if (err == NO_ERROR)
		err = sim->runtime.error;
	pthread_mutex_unlock(&sim->sync.state_mutex);
	return (err);
}
