/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   errors.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eamaral- <eamaral-@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/10 15:02:30 by eamaral-          #+#    #+#             */
/*   Updated: 2026/12/15 10:29:14 by eamaral-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static const char	*error_messages(t_error error)
{
	if (error == NEGATIVE_ERROR)
		return ("Error: negative number provided.");
	else if (error == ZERO_ERROR)
		return ("Error: zero is not a valid input.");
	else if (error == NON_DIGIT_ERROR)
		return ("Error: invalid integer format.");
	else if (error == MAX_INT_ERROR)
		return ("Error: integer exceeds maximum limit.");
	else if (error == ARGC_ERROR)
		return ("Error: incorrect number of arguments.");
	else if (error == NO_ERROR)
		return ("No error.");
	else if (error == SCHEDULER_ERROR)
		return ("Error: invalid scheduler specified.");
	else if (error == MALLOC_ERROR)
		return ("Error: memory allocation failed.");
	else if (error == MUTEX_ERROR)
		return ("Error: mutex initialization failed.");
	else if (error == THREAD_ERROR)
		return ("Error: thread creation failed.");
	else
		return ("Unknown error.");
}

int	print_error(t_error error)
{
	const char	*message;

	message = error_messages(error);
	if (error != NO_ERROR)
	{
		fprintf(stderr, "%s\n", message);
		return (1);
	}
	return (0);
}
