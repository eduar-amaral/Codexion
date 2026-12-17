/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   monitor.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eamaral- <eamaral-@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 21:34:18 by eamaral-          #+#    #+#             */
/*   Updated: 2026/12/17 21:34:23 by eamaral-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static int	inspect_coder(t_sim *sim, t_coder *coder)
{
	if (coder->progress.compiles_done
		>= sim->config.compiles_required)
		return (1);
	if (get_time_in_ms() - coder->progress.last_compile_start
		>= sim->config.time_to_burnout)
		return (2);
	return (0);
}

static int	check_state(t_sim *sim, int *burnout_id)
{
	int	i;
	int	status;
	int	done;

	done = 1;
	*burnout_id = 0;
	pthread_mutex_lock(&sim->sync.state_mutex);
	i = 0;
	while (i < sim->config.number_of_coders)
	{
		status = inspect_coder(sim, &sim->resources.coders[i]);
		if (status != 1)
			done = 0;
		if (status == 2 && *burnout_id == 0)
			*burnout_id = sim->resources.coders[i].id;
		i++;
	}
	pthread_mutex_unlock(&sim->sync.state_mutex);
	if (done)
		return (1);
	return (*burnout_id != 0);
}

void	*monitor_routine(void *arg)
{
	t_sim	*sim;
	int		burnout_id;

	sim = (t_sim *)arg;
	while (!is_stopped(sim))
	{
		if (check_state(sim, &burnout_id))
		{
			if (log_stop(sim, burnout_id))
				return (NULL);
		}
		usleep(1000);
	}
	return (NULL);
}
