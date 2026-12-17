/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   coder.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eamaral- <eamaral-@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 20:33:44 by eamaral-          #+#    #+#             */
/*   Updated: 2026/12/17 20:33:51 by eamaral-         ###   ########.fr       */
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
	long	end;

	if (!log_compile_start(coder))
		return (0);
	end = get_time_in_ms() + coder->sim->config.time_to_compile;
	while (!is_stopped(coder->sim) && get_time_in_ms() < end)
		usleep(500);
	pthread_mutex_lock(&coder->sim->sync.state_mutex);
	if (coder->sim->runtime.stop)
	{
		pthread_mutex_unlock(&coder->sim->sync.state_mutex);
		return (0);
	}
	coder->progress.compiles_done++;
	pthread_mutex_unlock(&coder->sim->sync.state_mutex);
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
	if (!do_step(coder, "is debugging",
			coder->sim->config.time_to_debug))
		return (0);
	return (do_step(coder, "is refactoring",
			coder->sim->config.time_to_refactor));
}

void	*coder_routine(void *arg)
{
	t_coder	*coder;

	coder = (t_coder *)arg;
	if (!coder->dongles.second)
	{
		lonely_coder(coder);
		return (NULL);
	}
	while (get_compiles_done(coder) < coder->sim->config.compiles_required
		&& !is_stopped(coder->sim))
	{
		if (!coder_cycle(coder))
			break ;
	}
	return (NULL);
}
