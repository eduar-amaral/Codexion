/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eamaral- <eamaral-@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 18:33:57 by eamaral-          #+#    #+#             */
/*   Updated: 2026/12/17 22:16:39 by eamaral-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

int	main(int argc, char **argv)
{
	t_sim		sim;
	t_error		error;
	const char	*error_arg;

	sim = (t_sim){0};
	error_arg = NULL;
	error = parse_args(argc, argv, &sim, &error_arg);
	if (error != NO_ERROR)
		return (print_error(error, error_arg));
	error = init_sim(&sim);
	if (error == NO_ERROR)
		error = run_simulation(&sim);
	cleanup_sim(&sim);
	if (error != NO_ERROR)
		return (print_error(error, NULL));
	return (0);
}
