/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heap.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eamaral- <eamaral-@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 18:22:38 by eamaral-          #+#    #+#             */
/*   Updated: 2026/12/17 21:04:34 by eamaral-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static int	grow_heap(t_heap *heap)
{
	t_coder	**items;
	int		capacity;
	int		i;

	capacity = 2;
	if (heap->capacity > 0)
	{
		if (heap->capacity > INT_MAX / 2)
			return (0);
		capacity = heap->capacity * 2;
	}
	items = malloc(sizeof(t_coder *) * capacity);
	if (!items)
		return (0);
	i = 0;
	while (i < heap->size)
	{
		items[i] = heap->items[i];
		i++;
	}
	free(heap->items);
	heap->items = items;
	heap->capacity = capacity;
	return (1);
}

int	heap_push(t_heap *heap, t_coder *coder, t_scheduler mode)
{
	if (heap->size == heap->capacity && !grow_heap(heap))
		return (0);
	heap->items[heap->size++] = coder;
	heap_sift_up(heap, heap->size - 1, mode);
	return (1);
}

void	heap_remove(t_heap *heap, t_coder *coder, t_scheduler mode)
{
	int	i;

	i = 0;
	while (i < heap->size && heap->items[i] != coder)
		i++;
	if (i == heap->size)
		return ;
	heap->size--;
	heap->items[i] = heap->items[heap->size];
	heap->items[heap->size] = NULL;
	if (i < heap->size && i > 0
		&& is_better(heap->items[i], heap->items[(i - 1) / 2], mode))
		heap_sift_up(heap, i, mode);
	else if (i < heap->size)
		heap_sift_down(heap, i, mode);
}
