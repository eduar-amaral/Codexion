/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   wait.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eamaral- <eamaral-@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 21:00:43 by eamaral-          #+#    #+#             */
/*   Updated: 2026/12/17 21:00:48 by eamaral-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static void	lock_wait_pair(t_coder *coder)
{
	pthread_mutex_lock(&coder->dongles.first->mutex);
	pthread_mutex_lock(&coder->dongles.second->mutex);
}

static long	pair_ready_at(t_coder *coder)
{
	long	ready;

	if (coder->dongles.first->taken || coder->dongles.second->taken)
		return (LONG_MAX);
	ready = coder->dongles.first->free_at;
	if (coder->dongles.second->free_at > ready)
		ready = coder->dongles.second->free_at;
	return (ready);
}

static long	check_cooldown(t_coder *coder, long now)
{
	long	ready;

	lock_wait_pair(coder);
	ready = pair_ready_at(coder);
	pthread_mutex_unlock(&coder->dongles.second->mutex);
	pthread_mutex_unlock(&coder->dongles.first->mutex);
	if (ready <= now)
		return (LONG_MAX);
	return (ready);
}

static long	next_cooldown(t_sim *sim)
{
	t_coder	*coder;
	long	next;
	long	ready;
	long	now;
	int		i;

	next = LONG_MAX;
	now = get_time_in_ms();
	i = 0;
	while (i < sim->resources.heap.size)
	{
		coder = sim->resources.heap.items[i];
		ready = check_cooldown(coder, now);
		if (ready < next)
			next = ready;
		if (sim->config.scheduler == FIFO)
			break ;
		i++;
	}
	return (next);
}

void	scheduler_wait(t_sim *sim)
{
	struct timespec	until;
	long			wake_at;

	wake_at = next_cooldown(sim);
	if (wake_at == LONG_MAX)
		pthread_cond_wait(&sim->sync.scheduler_cond,
			&sim->sync.scheduler_mutex);
	else
	{
		until.tv_sec = wake_at / 1000;
		until.tv_nsec = (wake_at % 1000) * 1000000L;
		pthread_cond_timedwait(&sim->sync.scheduler_cond,
			&sim->sync.scheduler_mutex, &until);
	}
}
