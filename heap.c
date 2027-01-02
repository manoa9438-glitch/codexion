/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heap.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: manoa <manoa@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/30 11:19:45 by mabrugge          #+#    #+#             */
/*   Updated: 2027/01/02 16:27:26 by manoa            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "header.h"

int	heap_push(t_heap *heap, t_coder *coder)
{
	if (!heap || !coder || heap->size >= heap->capacity)
		return (0);
	heap->items[heap->size] = coder;
	sift_up(heap, heap->size);
	heap->size++;
	return (1);
}

// delete first coder
t_coder	*heap_pop(t_heap *heap)
{
	t_coder	*top;

	if (!heap || heap->size <= 0)
		return (NULL);
	top = heap->items[0];
	heap->size--;
	if (heap->size > 0)
	{
		heap->items[0] = heap->items[heap->size];
		sift_down(heap, 0);
	}
	return (top);
}

t_coder	*heap_peek(t_heap *heap)
{
	if (!heap || heap->size <= 0)
		return (NULL);
	return (heap->items[0]);
}

t_heap	*heap_init(int capacity, int is_edf)
{
	t_heap	*heap;

	heap = malloc(sizeof(t_heap));
	if (!heap)
		return (NULL);
	heap->items = malloc(sizeof(t_coder *) * capacity);
	if (!heap->items)
	{
		free(heap);
		return (NULL);
	}
	heap->size = 0;
	heap->capacity = capacity;
	heap->is_edf = is_edf;
	return (heap);
}

void	heap_destroy(t_heap *heap)
{
	if (!heap)
		return ;
	free(heap->items);
	free(heap);
}
