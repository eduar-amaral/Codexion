/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   acquire.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eamaral- <eamaral-@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 20:36:13 by eamaral-          #+#    #+#             */
/*   Updated: 2026/12/17 20:36:19 by eamaral-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static void	record_queue_error(t_sim *sim)
{
	pthread_mutex_lock(&sim->sync.state_mutex);
	if (sim->runtime.error == NO_ERROR)
		sim->runtime.error = MALLOC_HEAP_ERROR;
	pthread_mutex_unlock(&sim->sync.state_mutex);
	request_stop(sim);
}

static int	wait_for_grant(t_coder *coder)
{
	t_sim	*sim;

	sim = coder->sim;
	while (!coder->request.granted && !is_stopped(sim))
	{
		scheduler_dispatch(sim);
		if (!coder->request.granted && !is_stopped(sim))
			scheduler_wait(sim);
	}
	return (coder->request.granted);
}

static int	acquire_pair(t_coder *coder)
{
	t_sim	*sim;
	int		queued;
	int		granted;

	sim = coder->sim;
	queued = queue_request(coder);
	if (queued < 0)
	{
		record_queue_error(sim);
		return (0);
	}
	if (!queued)
		return (0);
	pthread_mutex_lock(&sim->sync.scheduler_mutex);
	granted = wait_for_grant(coder);
	if (!granted && coder->request.waiting)
	{
		heap_remove(&sim->resources.heap, coder, sim->config.scheduler);
		coder->request.waiting = 0;
	}
	pthread_mutex_unlock(&sim->sync.scheduler_mutex);
	return (granted);
}

int	take_single(t_coder *coder)
{
	t_dongle	*dongle;
	int			stopped;

	dongle = coder->dongles.first;
	pthread_mutex_lock(&dongle->mutex);
	pthread_mutex_lock(&coder->sim->sync.state_mutex);
	stopped = coder->sim->runtime.stop;
	if (!stopped)
		dongle->taken = 1;
	pthread_mutex_unlock(&coder->sim->sync.state_mutex);
	pthread_mutex_unlock(&dongle->mutex);
	if (!stopped)
		log_state(coder->sim, coder->id, "has taken a dongle");
	return (!stopped);
}

int	take_dongles(t_coder *coder)
{
	if (!coder->dongles.second)
		return (take_single(coder));
	return (acquire_pair(coder));
}
