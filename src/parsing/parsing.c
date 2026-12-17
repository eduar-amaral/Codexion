/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eamaral- <eamaral-@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 22:19:15 by eamaral-          #+#    #+#             */
/*   Updated: 2026/12/17 22:19:22 by eamaral-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static const char	*get_argument_name(int index)
{
	if (index == 0)
		return ("number_of_coders");
	if (index == 1)
		return ("time_to_burnout");
	if (index == 2)
		return ("time_to_compile");
	if (index == 3)
		return ("time_to_debug");
	if (index == 4)
		return ("time_to_refactor");
	if (index == 5)
		return ("number_of_compiles_required");
	return ("dongle_cooldown");
}

static t_error	parse_int(const char *str, int *value)
{
	long	result;
	int		digit;

	if (*str == '\0')
		return (NON_DIGIT_ERROR);
	if (*str == '-')
		return (NEGATIVE_ERROR);
	result = 0;
	while (*str)
	{
		if (*str < '0' || *str > '9')
			return (NON_DIGIT_ERROR);
		digit = *str - '0';
		if (result > (INT_MAX - digit) / 10)
			return (MAX_INT_ERROR);
		result = result * 10 + digit;
		str++;
	}
	*value = (int)result;
	return (NO_ERROR);
}

static t_error	parse_scheduler(const char *str, t_sim *sim,
		const char **error_arg)
{
	if (strcmp(str, "fifo") == 0)
		sim->config.scheduler = FIFO;
	else if (strcmp(str, "edf") == 0)
		sim->config.scheduler = EDF;
	else
	{
		*error_arg = "scheduler";
		return (SCHEDULER_ERROR);
	}
	return (NO_ERROR);
}

static t_error	parse_numbers(char **argv, int *values,
		const char **error_arg)
{
	t_error	err;
	int		i;

	i = 0;
	while (i < 7)
	{
		*error_arg = get_argument_name(i);
		err = parse_int(argv[i + 1], &values[i]);
		if (err != NO_ERROR)
			return (err);
		if (values[i] == 0 && i != 3 && i != 4 && i != 6)
			return (ZERO_ERROR);
		if (i == 0 && values[i] > 200)
			return (CODERS_LIMIT_ERROR);
		i++;
	}
	return (NO_ERROR);
}

t_error	parse_args(int argc, char **argv, t_sim *sim,
		const char **error_arg)
{
	t_error	err;
	int		values[7];

	*error_arg = NULL;
	if (argc != 9)
		return (ARGC_ERROR);
	err = parse_numbers(argv, values, error_arg);
	if (err != NO_ERROR)
		return (err);
	sim->config.number_of_coders = values[0];
	sim->config.time_to_burnout = values[1];
	sim->config.time_to_compile = values[2];
	sim->config.time_to_debug = values[3];
	sim->config.time_to_refactor = values[4];
	sim->config.compiles_required = values[5];
	sim->config.dongle_cooldown = values[6];
	return (parse_scheduler(argv[8], sim, error_arg));
}
