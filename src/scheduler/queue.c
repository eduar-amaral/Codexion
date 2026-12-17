/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   queue.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eamaral- <eamaral-@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 19:05:26 by eamaral-          #+#    #+#             */
/*   Updated: 2026/12/17 21:10:37 by eamaral-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static int	insert_request(t_coder *coder, t_sim *sim)
{
	coder->request.ticket = ++sim->runtime.next_ticket;
	coder->request.deadline = coder->progress.last_compile_start
		+ sim->config.time_to_burnout;
	coder->request.waiting = 1;
	coder->request.granted = 0;
	if (!heap_push(&sim->resources.heap, coder, sim->config.scheduler))
	{
		coder->request.waiting = 0;
		return (-1);
	}
	return (1);
}

int	queue_request(t_coder *coder)
{
	t_sim	*sim;
	int		result;

	sim = coder->sim;
	pthread_mutex_lock(&sim->sync.scheduler_mutex);
	pthread_mutex_lock(&sim->sync.state_mutex);
	result = !sim->runtime.stop;
	if (result)
		result = insert_request(coder, sim);
	pthread_mutex_unlock(&sim->sync.state_mutex);
	if (result > 0)
		pthread_cond_broadcast(&sim->sync.scheduler_cond);
	pthread_mutex_unlock(&sim->sync.scheduler_mutex);
	return (result);
}
