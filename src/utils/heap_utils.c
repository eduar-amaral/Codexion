/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heap_utils.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eamaral- <eamaral-@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/16 15:05:28 by eamaral-          #+#    #+#             */
/*   Updated: 2026/12/16 15:05:32 by eamaral-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

int	is_better(t_coder *a, t_coder *b, t_scheduler mode)
{
	if (mode == FIFO)
	{
		if (a->ticket != b->ticket)
			return (a->ticket < b->ticket);
		return (a->id < b->id);
	}
	if (a->deadline != b->deadline)
		return (a->deadline < b->deadline);
	return (a->id < b->id);
}

int	dongle_is_available(t_dongle *dongle, t_coder *coder)
{
	return (heap_peek(&dongle->queue) == coder && !dongle->taken
		&& get_time_in_ms() >= dongle->free_at);
}

static void	swap_items(t_coder **a, t_coder **b)
{
	t_coder	*tmp;

	tmp = *a;
	*a = *b;
	*b = tmp;
}

void	heap_sift_up(t_heap *h, int i, t_scheduler mode)
{
	int	parent;

	while (i > 0)
	{
		parent = (i - 1) / 2;
		if (!is_better(h->items[i], h->items[parent], mode))
			return ;
		swap_items(&h->items[i], &h->items[parent]);
		i = parent;
	}
}

void	heap_sift_down(t_heap *h, int i, t_scheduler mode)
{
	int	best;

	while (1)
	{
		best = i;
		if (2 * i + 1 < h->size
			&& is_better(h->items[2 * i + 1], h->items[best], mode))
			best = 2 * i + 1;
		if (2 * i + 2 < h->size
			&& is_better(h->items[2 * i + 2], h->items[best], mode))
			best = 2 * i + 2;
		if (best == i)
			return ;
		swap_items(&h->items[i], &h->items[best]);
		i = best;
	}
}
