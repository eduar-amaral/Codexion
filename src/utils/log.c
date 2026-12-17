/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   log.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eamaral- <eamaral-@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/17 21:33:57 by eamaral-          #+#    #+#             */
/*   Updated: 2026/12/17 21:33:59 by eamaral-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

int	log_compile_start(t_coder *coder)
{
	t_sim	*sim;
	long	now;
	long	timestamp;

	sim = coder->sim;
	pthread_mutex_lock(&sim->sync.log_mutex);
	pthread_mutex_lock(&sim->sync.state_mutex);
	now = get_time_in_ms();
	if (sim->runtime.stop || now - coder->progress.last_compile_start
		>= sim->config.time_to_burnout)
	{
		pthread_mutex_unlock(&sim->sync.state_mutex);
		pthread_mutex_unlock(&sim->sync.log_mutex);
		return (0);
	}
	coder->progress.last_compile_start = now;
	pthread_mutex_unlock(&sim->sync.state_mutex);
	timestamp = now - sim->runtime.start_time;
	printf("%ld %d has taken a dongle\n", timestamp, coder->id);
	printf("%ld %d has taken a dongle\n", timestamp, coder->id);
	printf("%ld %d is compiling\n", timestamp, coder->id);
	pthread_mutex_unlock(&sim->sync.log_mutex);
	return (1);
}

int	is_stopped(t_sim *sim)
{
	int	stopped;

	pthread_mutex_lock(&sim->sync.state_mutex);
	stopped = sim->runtime.stop;
	pthread_mutex_unlock(&sim->sync.state_mutex);
	return (stopped);
}

void	log_state(t_sim *sim, int id, const char *msg)
{
	pthread_mutex_lock(&sim->sync.log_mutex);
	if (!is_stopped(sim))
		printf("%ld %d %s\n", get_time_in_ms() - sim->runtime.start_time,
			id, msg);
	pthread_mutex_unlock(&sim->sync.log_mutex);
}

static int	confirm_burnout(t_sim *sim, int id)
{
	int		i;
	long	now;

	now = get_time_in_ms();
	i = 0;
	while (i < sim->config.number_of_coders)
	{
		if (sim->resources.coders[i].id == id)
		{
			if (sim->resources.coders[i].progress.compiles_done
				>= sim->config.compiles_required)
				return (0);
			return (now - sim->resources.coders[i].progress.last_compile_start
				>= sim->config.time_to_burnout);
		}
		i++;
	}
	return (0);
}

int	log_stop(t_sim *sim, int burnout_id)
{
	pthread_mutex_lock(&sim->sync.log_mutex);
	pthread_mutex_lock(&sim->sync.state_mutex);
	if (sim->runtime.stop)
	{
		pthread_mutex_unlock(&sim->sync.state_mutex);
		pthread_mutex_unlock(&sim->sync.log_mutex);
		return (1);
	}
	if (burnout_id != 0 && !confirm_burnout(sim, burnout_id))
	{
		pthread_mutex_unlock(&sim->sync.state_mutex);
		pthread_mutex_unlock(&sim->sync.log_mutex);
		return (0);
	}
	sim->runtime.stop = 1;
	pthread_mutex_unlock(&sim->sync.state_mutex);
	if (burnout_id != 0)
		printf("%ld %d burned out\n",
			get_time_in_ms() - sim->runtime.start_time, burnout_id);
	pthread_mutex_unlock(&sim->sync.log_mutex);
	pthread_mutex_lock(&sim->sync.scheduler_mutex);
	pthread_cond_broadcast(&sim->sync.scheduler_cond);
	pthread_mutex_unlock(&sim->sync.scheduler_mutex);
	return (1);
}
