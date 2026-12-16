/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eamaral- <eamaral-@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/09 14:26:46 by eamaral-          #+#    #+#             */
/*   Updated: 2026/12/16 16:04:45 by eamaral-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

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

static t_error	check_zero(int value)
{
	if (value == 0)
		return (ZERO_ERROR);
	return (NO_ERROR);
}

static t_error	parse_scheduler(const char *str, t_sim *sim)
{
	if (strcmp(str, "fifo") == 0)
		sim->scheduler = FIFO;
	else if (strcmp(str, "edf") == 0)
		sim->scheduler = EDF;
	else
		return (SCHEDULER_ERROR);
	return (NO_ERROR);
}

static t_error	parse_numbers(char **argv, int *values)
{
	t_error	err;
	int		i;

	i = 0;
	while (i < 7)
	{
		err = parse_int(argv[i + 1], &values[i]);
		if (err != NO_ERROR)
			return (err);
		err = check_zero(values[i]);
		if (err != NO_ERROR)
			return (err);
		i++;
	}
	return (NO_ERROR);
}

t_error	parse_args(int argc, char **argv, t_sim *sim)
{
	t_error	err;
	int		values[7];

	if (argc != 9)
		return (ARGC_ERROR);
	err = parse_numbers(argv, values);
	if (err != NO_ERROR)
		return (err);
	sim->number_of_coders = values[0];
	sim->time_to_burnout = values[1];
	sim->time_to_compile = values[2];
	sim->time_to_debug = values[3];
	sim->time_to_refactor = values[4];
	sim->compiles_required = values[5];
	sim->dongle_cooldown = values[6];
	return (parse_scheduler(argv[8], sim));
}
