/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heap_order.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eamaral- <eamaral-@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 17:59:09 by eamaral-          #+#    #+#             */
/*   Updated: 2026/12/17 21:05:03 by eamaral-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

int	is_better(t_coder *a, t_coder *b, t_scheduler mode)
{
	if (mode == FIFO)
	{
		if (a->request.ticket != b->request.ticket)
			return (a->request.ticket < b->request.ticket);
		return (a->id < b->id);
	}
	else if (mode == EDF)
	{
		if (a->request.deadline != b->request.deadline)
			return (a->request.deadline < b->request.deadline);
		if (a->request.ticket != b->request.ticket)
			return (a->request.ticket < b->request.ticket);
		return (a->id < b->id);
	}
	return (0);
}

static void	swap_items(t_coder **a, t_coder **b)
{
	t_coder	*tmp;

	tmp = *a;
	*a = *b;
	*b = tmp;
}

void	heap_sift_up(t_heap *heap, int index, t_scheduler mode)
{
	int	parent;

	while (index > 0)
	{
		parent = (index - 1) / 2;
		if (!is_better(heap->items[index], heap->items[parent], mode))
			return ;
		swap_items(&heap->items[index], &heap->items[parent]);
		index = parent;
	}
}

void	heap_sift_down(t_heap *heap, int index, t_scheduler mode)
{
	int	best;

	while (1)
	{
		best = index;
		if (2 * index + 1 < heap->size
			&& is_better(heap->items[2 * index + 1], heap->items[best], mode))
			best = 2 * index + 1;
		if (2 * index + 2 < heap->size
			&& is_better(heap->items[2 * index + 2], heap->items[best], mode))
			best = 2 * index + 2;
		if (best == index)
			return ;
		swap_items(&heap->items[index], &heap->items[best]);
		index = best;
	}
}
