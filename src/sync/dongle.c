/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dongle.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eamaral- <eamaral-@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/15 11:52:49 by eamaral-          #+#    #+#             */
/*   Updated: 2026/12/16 15:17:39 by eamaral-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

void	wait_for_dongle(t_dongle *dongle, t_coder *coder)
{
	struct timespec	until;
	long			wait_ms;

	wait_ms = dongle->free_at - get_time_in_ms();
	if (heap_peek(&dongle->queue) == coder && !dongle->taken && wait_ms > 0)
	{
		clock_gettime(CLOCK_REALTIME, &until);
		until.tv_sec += wait_ms / 1000;
		until.tv_nsec += (wait_ms % 1000) * 1000000;
		if (until.tv_nsec >= 1000000000)
		{
			until.tv_sec++;
			until.tv_nsec -= 1000000000;
		}
		pthread_cond_timedwait(&dongle->cond, &dongle->mutex, &until);
	}
	else
		pthread_cond_wait(&dongle->cond, &dongle->mutex);
}

static t_error	init_one(t_dongle *d)
{
	memset(d, 0, sizeof(t_dongle));
	if (pthread_mutex_init(&d->mutex, NULL) != 0)
		return (MUTEX_ERROR);
	if (pthread_cond_init(&d->cond, NULL) != 0)
	{
		pthread_mutex_destroy(&d->mutex);
		return (MUTEX_ERROR);
	}
	return (NO_ERROR);
}

t_error	init_dongles(t_sim *sim)
{
	int		i;
	t_error	err;

	sim->dongles = malloc(sizeof(t_dongle) * sim->number_of_coders);
	if (!sim->dongles)
		return (MALLOC_ERROR);
	i = 0;
	while (i < sim->number_of_coders)
	{
		err = init_one(&sim->dongles[i]);
		if (err != NO_ERROR)
			return (err);
		sim->dongles_inited++;
		i++;
	}
	return (NO_ERROR);
}

int	take_dongles(t_coder *coder)
{
	if (!acquire_dongle(coder, coder->first_dongle))
		return (0);
	if (coder->second_dongle
		&& !acquire_dongle(coder, coder->second_dongle))
	{
		release_dongle(coder, coder->first_dongle);
		return (0);
	}
	return (1);
}

void	release_dongles(t_coder *coder)
{
	if (coder->second_dongle)
		release_dongle(coder, coder->second_dongle);
	release_dongle(coder, coder->first_dongle);
}
