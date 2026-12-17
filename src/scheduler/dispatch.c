/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dispatch.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eamaral- <eamaral-@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 21:00:18 by eamaral-          #+#    #+#             */
/*   Updated: 2026/12/17 21:00:23 by eamaral-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static void	lock_pair(t_coder *coder)
{
	pthread_mutex_lock(&coder->dongles.first->mutex);
	pthread_mutex_lock(&coder->dongles.second->mutex);
}

static int	pair_available(t_coder *coder)
{
	t_dongle	*first;
	t_dongle	*second;
	long		now;
	int			available;

	first = coder->dongles.first;
	second = coder->dongles.second;
	lock_pair(coder);
	now = get_time_in_ms();
	available = !first->taken && !second->taken
		&& first->free_at <= now && second->free_at <= now;
	pthread_mutex_unlock(&second->mutex);
	pthread_mutex_unlock(&first->mutex);
	return (available);
}

static int	reserve_pair(t_coder *coder)
{
	t_dongle	*first;
	t_dongle	*second;
	long		now;
	int			available;

	first = coder->dongles.first;
	second = coder->dongles.second;
	lock_pair(coder);
	now = get_time_in_ms();
	available = !first->taken && !second->taken
		&& first->free_at <= now && second->free_at <= now;
	if (available)
	{
		first->taken = 1;
		second->taken = 1;
		coder->request.granted = 1;
		coder->request.waiting = 0;
	}
	pthread_mutex_unlock(&second->mutex);
	pthread_mutex_unlock(&first->mutex);
	return (available);
}

static t_coder	*best_candidate(t_sim *sim)
{
	t_coder	*best;
	t_coder	*candidate;
	int		i;

	best = NULL;
	i = 0;
	while (i < sim->resources.heap.size)
	{
		candidate = sim->resources.heap.items[i];
		if (pair_available(candidate)
			&& (!best || is_better(candidate, best, sim->config.scheduler)))
			best = candidate;
		if (sim->config.scheduler == FIFO)
			break ;
		i++;
	}
	return (best);
}

void	scheduler_dispatch(t_sim *sim)
{
	t_coder	*best;

	while (!is_stopped(sim))
	{
		best = best_candidate(sim);
		if (!best)
			break ;
		if (!reserve_pair(best))
			break ;
		heap_remove(&sim->resources.heap, best, sim->config.scheduler);
	}
	pthread_cond_broadcast(&sim->sync.scheduler_cond);
}
