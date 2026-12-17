/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dongle.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eamaral- <eamaral-@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 18:38:51 by eamaral-          #+#    #+#             */
/*   Updated: 2026/12/17 18:38:56 by eamaral-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static t_error	init_one(t_dongle *dongle)
{
	memset(dongle, 0, sizeof(t_dongle));
	if (pthread_mutex_init(&dongle->mutex, NULL) != 0)
		return (MUTEX_DONGLE_ERROR);
	return (NO_ERROR);
}

t_error	init_dongles(t_sim *sim)
{
	int		i;
	t_error	err;

	sim->resources.dongles = malloc(sizeof(t_dongle)
			* sim->config.number_of_coders);
	if (!sim->resources.dongles)
		return (MALLOC_DONGLES_ERROR);
	i = 0;
	while (i < sim->config.number_of_coders)
	{
		err = init_one(&sim->resources.dongles[i]);
		if (err != NO_ERROR)
			return (err);
		sim->resources.dongles_inited++;
		i++;
	}
	return (NO_ERROR);
}

void	release_dongle(t_coder *coder, t_dongle *dongle)
{
	pthread_mutex_lock(&coder->sim->sync.scheduler_mutex);
	pthread_mutex_lock(&dongle->mutex);
	dongle->taken = 0;
	dongle->free_at = get_time_in_ms()
		+ coder->sim->config.dongle_cooldown;
	pthread_cond_broadcast(&coder->sim->sync.scheduler_cond);
	pthread_mutex_unlock(&dongle->mutex);
	pthread_mutex_unlock(&coder->sim->sync.scheduler_mutex);
}

void	release_dongles(t_coder *coder)
{
	if (coder->dongles.second)
		release_dongle(coder, coder->dongles.second);
	release_dongle(coder, coder->dongles.first);
}
