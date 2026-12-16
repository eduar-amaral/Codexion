/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heap.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eamaral- <eamaral-@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/16 11:37:49 by eamaral-          #+#    #+#             */
/*   Updated: 2026/12/16 16:03:46 by eamaral-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

int	heap_push(t_heap *h, t_coder *c, t_scheduler mode)
{
	if (h->size >= HEAP_CAP)
		return (0);
	h->items[h->size] = c;
	h->size++;
	heap_sift_up(h, h->size - 1, mode);
	return (1);
}

t_coder	*heap_pop(t_heap *h, t_scheduler mode)
{
	t_coder	*top;

	if (h->size == 0)
		return (NULL);
	top = h->items[0];
	h->size--;
	h->items[0] = h->items[h->size];
	h->items[h->size] = NULL;
	if (h->size > 0)
		heap_sift_down(h, 0, mode);
	return (top);
}

void	heap_remove(t_heap *h, t_coder *c, t_scheduler mode)
{
	int	i;

	i = 0;
	while (i < h->size && h->items[i] != c)
		i++;
	if (i == h->size)
		return ;
	h->size--;
	h->items[i] = h->items[h->size];
	h->items[h->size] = NULL;
	if (i < h->size)
	{
		if (i > 0 && is_better(h->items[i], h->items[(i - 1) / 2], mode))
			heap_sift_up(h, i, mode);
		else
			heap_sift_down(h, i, mode);
	}
}

t_coder	*heap_peek(t_heap *h)
{
	if (h->size == 0)
		return (NULL);
	return (h->items[0]);
}
