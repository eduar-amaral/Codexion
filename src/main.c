/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eamaral- <eamaral-@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/09 13:57:05 by eamaral-          #+#    #+#             */
/*   Updated: 2026/12/15 10:27:01 by eamaral-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

int	main(int argc, char **argv)
{
	t_sim	sim;
	t_error	error;

	memset(&sim, 0, sizeof(sim));
	error = parse_args(argc, argv, &sim);
	if (error != NO_ERROR)
		return (print_error(error));
	error = init_sim(&sim);
	if (error == NO_ERROR)
		error = run_simulation(&sim);
	cleanup_sim(&sim);
	if (error != NO_ERROR)
		return (print_error(error));
	return (0);
}
