/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   moov_heap.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: manoa <manoa@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2027/01/02 16:04:44 by manoa             #+#    #+#             */
/*   Updated: 2027/01/02 16:34:20 by manoa            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "header.h"

void	swap_coders(t_heap *heap, int a, int b)
{
	t_coder	*tmp;

	tmp = heap->items[a];
	heap->items[a] = heap->items[b];
	heap->items[b] = tmp;
}

void	sift_up(t_heap *heap, int i)
{
	int	parent;

	while (i > 0)
	{
		parent = (i - 1) / 2;
		if (!has_priority(heap, heap->items[i], heap->items[parent]))
			return ;
		swap_coders(heap, i, parent);
		i = parent;
	}
}

void	sift_down(t_heap *heap, int i)
{
	int	child;

	while (2 * i + 1 < heap->size)
	{
		child = 2 * i + 1;
		if (child + 1 < heap->size && has_priority(heap,
				heap->items[child + 1], heap->items[child]))
			child++;
		if (!has_priority(heap, heap->items[child], heap->items[i]))
			return ;
		swap_coders(heap, i, child);
		i = child;
	}
}

int	has_priority(t_heap *heap, t_coder *a, t_coder *b)
{
	if (heap->is_edf && a->last_compile_start != b->last_compile_start)
		return (a->last_compile_start < b->last_compile_start);
	return (a->arrival_seq < b->arrival_seq);
}
