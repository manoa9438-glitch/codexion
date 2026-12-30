/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heap.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mabrugge <mabrugge@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/30 11:19:45 by mabrugge          #+#    #+#             */
/*   Updated: 2026/12/30 11:50:35 by mabrugge         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "header.h"

int heap_push(t_heap *heap, t_coder *coder)
{
	if (!heap || !coder || heap->size >= heap->capacity)
		return (0);
	heap->items[heap->size] = coder;
	sift_up(heap, heap->size);
	heap->size++;
	return (1);
}


t_coder *heap_pop(t_heap *heap)
{
	t_coder *top;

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

void heap_remove(t_heap *heap, t_coder *coder)
{
	int i;

    if (!heap || !coder)
        return ;
    i = 0;
    while (i < heap->size && heap->items[i] != coder)
        i++;
    if (i == heap->size)
        return ;
    heap->size--;
    if (i < heap->size)
    {
        heap->items[i] = heap->items[heap->size];
        sift_up(heap, i);
        sift_down(heap, i);
    }
}