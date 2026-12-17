/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   errors.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eamaral- <eamaral-@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 22:15:59 by eamaral-          #+#    #+#             */
/*   Updated: 2026/12/17 22:16:04 by eamaral-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static int	print_parsing_error(t_error error, const char *argument)
{
	if (error == ARGC_ERROR)
		fprintf(stderr, "Error: incorrect number of arguments.\n");
	else if (error == NON_DIGIT_ERROR)
		fprintf(stderr, "Error: %s: invalid integer format.\n", argument);
	else if (error == NEGATIVE_ERROR)
		fprintf(stderr, "Error: %s: negative value.\n", argument);
	else if (error == ZERO_ERROR)
		fprintf(stderr, "Error: %s: value cannot be zero.\n", argument);
	else if (error == MAX_INT_ERROR)
		fprintf(stderr, "Error: %s: integer exceeds INT_MAX.\n", argument);
	else if (error == CODERS_LIMIT_ERROR)
		fprintf(stderr, "Error: number_of_coders: maximum is 200.\n");
	else if (error == SCHEDULER_ERROR)
		fprintf(stderr, "Error: scheduler: invalid value. Use fifo or edf.\n");
	else
		return (0);
	return (1);
}

static int	print_memory_error(t_error error)
{
	if (error == MALLOC_CODERS_ERROR)
		fprintf(stderr, "Error: failed to allocate coders.\n");
	else if (error == MALLOC_DONGLES_ERROR)
		fprintf(stderr, "Error: failed to allocate dongles.\n");
	else if (error == MALLOC_HEAP_ERROR)
		fprintf(stderr, "Error: failed to allocate scheduler heap.\n");
	else
		return (0);
	return (1);
}

static int	print_sync_error(t_error error)
{
	if (error == MUTEX_LOG_ERROR)
		fprintf(stderr, "Error: failed to initialize log mutex.\n");
	else if (error == MUTEX_STATE_ERROR)
		fprintf(stderr, "Error: failed to initialize state mutex.\n");
	else if (error == MUTEX_DONGLE_ERROR)
		fprintf(stderr, "Error: failed to initialize dongle mutex.\n");
	else if (error == MUTEX_SCHEDULER_ERROR)
		fprintf(stderr, "Error: failed to initialize scheduler mutex.\n");
	else if (error == COND_SCHEDULER_ERROR)
		fprintf(stderr, "Error: failed to initialize scheduler condition.\n");
	else
		return (0);
	return (1);
}

static int	print_thread_error(t_error error)
{
	if (error == THREAD_CODER_ERROR)
		fprintf(stderr, "Error: failed to create coder thread.\n");
	else if (error == THREAD_MONITOR_ERROR)
		fprintf(stderr, "Error: failed to create monitor thread.\n");
	else
		return (0);
	return (1);
}

int	print_error(t_error error, const char *argument)
{
	if (error == NO_ERROR)
		return (0);
	if (print_parsing_error(error, argument))
		return (1);
	if (print_memory_error(error))
		return (1);
	if (print_sync_error(error))
		return (1);
	if (print_thread_error(error))
		return (1);
	fprintf(stderr, "Error: unknown error.\n");
	return (1);
}
