/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   monitor.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eamaral- <eamaral-@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/11 18:52:33 by eamaral-          #+#    #+#             */
/*   Updated: 2026/12/16 16:04:45 by eamaral-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static int	inspect_coder(t_sim *sim, t_coder *coder)
{
	if (coder->compiles_done >= sim->compiles_required)
		return (1);
	if (get_time_in_ms() - coder->last_compile_start
		>= sim->time_to_burnout)
		return (2);
	return (0);
}

static int	check_state(t_sim *sim, int *burnout_id)
{
	int		done;
	int		i;
	int		status;

	done = 1;
	*burnout_id = 0;
	pthread_mutex_lock(&sim->state_mutex);
	i = 0;
	while (i < sim->number_of_coders)
	{
		status = inspect_coder(sim, &sim->coders[i]);
		if (status != 1)
			done = 0;
		if (status == 2 && *burnout_id == 0)
			*burnout_id = sim->coders[i].id;
		i++;
	}
	if (done || *burnout_id != 0)
		sim->stop = 1;
	pthread_mutex_unlock(&sim->state_mutex);
	if (done)
		return (1);
	return (*burnout_id != 0);
}

void	*monitor_routine(void *arg)
{
	t_sim	*sim;
	int		burnout_id;
	int		status;

	sim = (t_sim *)arg;
	while (!is_stopped(sim))
	{
		status = check_state(sim, &burnout_id);
		if (status)
		{
			if (burnout_id != 0)
				log_burnout(sim, burnout_id);
			request_stop(sim);
			return (NULL);
		}
		usleep(1000);
	}
	return (NULL);
}
