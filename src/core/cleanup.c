/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cleanup.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eamaral- <eamaral-@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 18:39:43 by eamaral-          #+#    #+#             */
/*   Updated: 2026/12/17 18:39:50 by eamaral-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

void	cleanup_sim(t_sim *sim)
{
	int	i;

	i = 0;
	while (i < sim->resources.dongles_inited)
	{
		pthread_mutex_destroy(&sim->resources.dongles[i].mutex);
		i++;
	}
	free(sim->resources.dongles);
	free(sim->resources.coders);
	free(sim->resources.heap.items);
	if (sim->sync.scheduler_cond_initialized)
		pthread_cond_destroy(&sim->sync.scheduler_cond);
	if (sim->sync.scheduler_mutex_initialized)
		pthread_mutex_destroy(&sim->sync.scheduler_mutex);
	if (sim->sync.state_inited)
		pthread_mutex_destroy(&sim->sync.state_mutex);
	if (sim->sync.log_inited)
		pthread_mutex_destroy(&sim->sync.log_mutex);
}
