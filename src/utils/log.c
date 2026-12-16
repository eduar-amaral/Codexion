/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   log.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eamaral- <eamaral-@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/11 18:52:28 by eamaral-          #+#    #+#             */
/*   Updated: 2026/12/15 16:06:22 by eamaral-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

void	log_burnout(t_sim *sim, int id)
{
	pthread_mutex_lock(&sim->log_mutex);
	printf("%ld %d burned out\n", get_time_in_ms() - sim->start_time, id);
	pthread_mutex_unlock(&sim->log_mutex);
}

int	is_stopped(t_sim *sim)
{
	int	stopped;

	pthread_mutex_lock(&sim->state_mutex);
	stopped = sim->stop;
	pthread_mutex_unlock(&sim->state_mutex);
	return (stopped);
}

void	log_state(t_sim *sim, int id, const char *msg)
{
	pthread_mutex_lock(&sim->log_mutex);
	if (!is_stopped(sim))
		printf("%ld %d %s\n", get_time_in_ms() - sim->start_time, id, msg);
	pthread_mutex_unlock(&sim->log_mutex);
}
