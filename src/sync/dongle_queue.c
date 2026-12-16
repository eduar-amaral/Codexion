/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dongle_queue.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eamaral- <eamaral-@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/16 16:00:00 by eamaral-          #+#    #+#             */
/*   Updated: 2026/12/16 16:03:46 by eamaral-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static void	set_request_priority(t_coder *coder)
{
	pthread_mutex_lock(&coder->sim->state_mutex);
	coder->ticket = ++coder->sim->next_ticket;
	coder->deadline = coder->last_compile_start
		+ coder->sim->time_to_burnout;
	pthread_mutex_unlock(&coder->sim->state_mutex);
}

static void	remove_request(t_dongle *dongle, t_coder *coder)
{
	heap_remove(&dongle->queue, coder, coder->sim->scheduler);
	pthread_cond_broadcast(&dongle->cond);
}

static int	grant_dongle(t_coder *coder, t_dongle *dongle)
{
	(void)heap_pop(&dongle->queue, coder->sim->scheduler);
	dongle->taken = 1;
	pthread_mutex_unlock(&dongle->mutex);
	log_state(coder->sim, coder->id, "has taken a dongle");
	return (1);
}

int	acquire_dongle(t_coder *coder, t_dongle *dongle)
{
	pthread_mutex_lock(&dongle->mutex);
	set_request_priority(coder);
	if (!heap_push(&dongle->queue, coder, coder->sim->scheduler))
	{
		pthread_mutex_unlock(&dongle->mutex);
		return (0);
	}
	pthread_cond_broadcast(&dongle->cond);
	while (!is_stopped(coder->sim))
	{
		if (dongle_is_available(dongle, coder))
			return (grant_dongle(coder, dongle));
		wait_for_dongle(dongle, coder);
	}
	remove_request(dongle, coder);
	pthread_mutex_unlock(&dongle->mutex);
	return (0);
}

void	release_dongle(t_coder *coder, t_dongle *dongle)
{
	pthread_mutex_lock(&dongle->mutex);
	dongle->taken = 0;
	dongle->free_at = get_time_in_ms() + coder->sim->dongle_cooldown;
	pthread_cond_broadcast(&dongle->cond);
	pthread_mutex_unlock(&dongle->mutex);
}
