//     // printf("coders=%d burnout=%d compile=%d debug=%d refactor=%d compiles=%d cooldown=%d sched=%s\n",
// 	// config_file.number_of_coders,
// 	// config_file.time_to_burnout,
// 	// config_file.time_to_compile,
// 	// config_file.time_to_debug,
// 	// config_file.time_to_refactor,
// 	// config_file.number_of_compiles_required,
// 	// config_file.dongle_cooldown,
// 	// config_file.scheduler);


// // Ordre logique dans run_simulation

// //     1. Initialiser la structure globale (t_sim) : copier config_file, poser le start_time, initialiser les flags d'arrêt et compteurs.

// //     2. Initialiser les dongles : allouer les N dongles (taken, cooldown_until) et initialiser le mutex de chacun.

// //     3. Initialiser le scheduler / tas : allouer ta file de priorité globale (fifo ou edf) et initialiser son queue_mutex (ainsi que les mutex/cond de logs, d'état et d'attente).

// //     4. Initialiser les codeurs : préparer les N structures t_coder (ID, dongle gauche/droite, last_compile_start, compiles_done, pointeur vers t_sim).

// //     5. Lancer les threads : créer d'abord les N threads codeurs, puis le thread moniteur (ou juste après, en t'assurant que start_time est déjà posé).

// //     6. Attendre la fin : pthread_join sur le moniteur puis sur tous les threads codeurs (ou l'inverse, l'important est de tous les rejoindre).

// //     7. Nettoyage complet : détruire les pthread_cond_t et pthread_mutex_t, puis libérer le tas, les dongles, les codeurs et t_sim.



// #include <stdlib.h>
// #include <string.h>

// typedef struct s_heap
// {
// 	t_coder	**items;
// 	int		size;
// 	int		capacity;
// 	int		is_edf;
// }	t_heap;

// static int	coder_higher_priority(t_coder *a, t_coder *b, int is_edf)
// {
// 	if (is_edf)
// 	{
// 		if (a->deadline != b->deadline)
// 			return (a->deadline < b->deadline);
// 	}
// 	else
// 	{
// 		if (a->arrival_seq != b->arrival_seq)
// 			return (a->arrival_seq < b->arrival_seq);
// 	}
// 	return (a->id < b->id);
// }

// static void	swap_nodes(t_coder **a, t_coder **b)
// {
// 	t_coder	*tmp;

// 	tmp = *a;
// 	*a = *b;
// 	*b = tmp;
// }

// t_heap	*heap_init(int capacity, int is_edf)
// {
// 	t_heap	*heap;

// 	if (capacity <= 0)
// 		return (NULL);
// 	heap = malloc(sizeof(t_heap));
// 	if (!heap)
// 		return (NULL);
// 	heap->items = malloc(sizeof(t_coder *) * capacity);
// 	if (!heap->items)
// 	{
// 		free(heap);
// 		return (NULL);
// 	}
// 	heap->size = 0;
// 	heap->capacity = capacity;
// 	heap->is_edf = is_edf;
// 	return (heap);
// }

// int	heap_push(t_heap *heap, t_coder *coder)
// {
// 	int	i;
// 	int	parent;

// 	if (!heap || !coder || heap->size >= heap->capacity)
// 		return (0);
// 	i = heap->size;
// 	heap->items[i] = coder;
// 	heap->size++;
// 	while (i > 0)
// 	{
// 		parent = (i - 1) / 2;
// 		if (!coder_higher_priority(heap->items[i], heap->items[parent],
// 				heap->is_edf))
// 			break ;
// 		swap_nodes(&heap->items[i], &heap->items[parent]);
// 		i = parent;
// 	}
// 	return (1);
// }

// t_coder	*heap_peek(t_heap *heap)
// {
// 	if (!heap || heap->size == 0)
// 		return (NULL);
// 	return (heap->items[0]);
// }

// t_coder	*heap_pop(t_heap *heap)
// {
// 	t_coder	*top;
// 	int		i;
// 	int		best;

// 	if (!heap || heap->size == 0)
// 		return (NULL);
// 	top = heap->items[0];
// 	heap->size--;
// 	if (heap->size == 0)
// 		return (top);
// 	heap->items[0] = heap->items[heap->size];
// 	i = 0;
// 	while (1)
// 	{
// 		best = i;
// 		if (i * 2 + 1 < heap->size && coder_higher_priority(heap->items[i * 2 + 1],
// 				heap->items[best], heap->is_edf))
// 			best = i * 2 + 1;
// 		if (i * 2 + 2 < heap->size && coder_higher_priority(heap->items[i * 2 + 2],
// 				heap->items[best], heap->is_edf))
// 			best = i * 2 + 2;
// 		if (best == i)
// 			break ;
// 		swap_nodes(&heap->items[i], &heap->items[best]);
// 		i = best;
// 	}
// 	return (top);
// }

// void	heap_destroy(t_heap *heap)
// {
// 	if (!heap)
// 		return ;
// 	free(heap->items);
// 	free(heap);
// }