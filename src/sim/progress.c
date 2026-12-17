/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   progress.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eamaral- <eamaral-@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 18:53:04 by eamaral-          #+#    #+#             */
/*   Updated: 2026/12/17 21:27:38 by eamaral-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

long	get_compiles_done(t_coder *coder)
{
	long	count;

	pthread_mutex_lock(&coder->sim->sync.state_mutex);
	count = coder->progress.compiles_done;
	pthread_mutex_unlock(&coder->sim->sync.state_mutex);
	return (count);
}
