/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   coder.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eamaral- <eamaral-@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/15 10:17:13 by eamaral-          #+#    #+#             */
/*   Updated: 2026/12/15 14:04:36 by eamaral-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static void	lonely_coder(t_coder *coder)
{
	if (!take_dongles(coder))
		return ;
	while (!is_stopped(coder->sim))
		usleep(1000);
	release_dongles(coder);
}

static int	do_step(t_coder *coder, const char *msg, int duration)
{
	long	end;

	if (is_stopped(coder->sim))
		return (0);
	log_state(coder->sim, coder->id, msg);
	end = get_time_in_ms() + duration;
	while (!is_stopped(coder->sim) && get_time_in_ms() < end)
		usleep(500);
	return (!is_stopped(coder->sim));
}

static int	compile_step(t_coder *coder)
{
	pthread_mutex_lock(&coder->sim->state_mutex);
	coder->last_compile_start = get_time_in_ms();
	pthread_mutex_unlock(&coder->sim->state_mutex);
	if (!do_step(coder, "is compiling", coder->sim->time_to_compile))
		return (0);
	pthread_mutex_lock(&coder->sim->state_mutex);
	coder->compiles_done++;
	pthread_mutex_unlock(&coder->sim->state_mutex);
	return (1);
}

static int	coder_cycle(t_coder *coder)
{
	if (!take_dongles(coder))
		return (0);
	if (!compile_step(coder))
	{
		release_dongles(coder);
		return (0);
	}
	release_dongles(coder);
	if (!do_step(coder, "is debugging", coder->sim->time_to_debug))
		return (0);
	return (do_step(coder, "is refactoring", coder->sim->time_to_refactor));
}

void	*coder_routine(void *arg)
{
	t_coder	*coder;
	int		count;

	coder = (t_coder *)arg;
	if (!coder->second_dongle)
	{
		lonely_coder(coder);
		return (NULL);
	}
	count = 0;
	while (count < coder->sim->compiles_required && !is_stopped(coder->sim))
	{
		if (!coder_cycle(coder))
			break ;
		count++;
	}
	return (NULL);
}
