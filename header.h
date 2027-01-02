/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   header.h                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: manoa <manoa@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/28 14:59:44 by mabrugge          #+#    #+#             */
/*   Updated: 2027/01/02 16:25:31 by manoa            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef HEADER_H
# define HEADER_H

# include <limits.h>
# include <pthread.h>
# include <stdio.h>
# include <stdlib.h>
# include <string.h>
# include <sys/time.h>
# include <unistd.h>

typedef struct s_sim		t_sim;
typedef struct s_heap		t_heap;
typedef struct s_coder		t_coder;
typedef struct s_config		t_config;
typedef struct s_dongle		t_dongle;

// long : l heure en millisecondes est trop grande pour un int
struct s_dongle
{
	int					id;
	int					taken;
	long				cooldown_until;
	pthread_mutex_t		mutex;
};

struct s_config
{
	int					number_of_coders;
	int					time_to_burnout;
	int					time_to_compile;
	int					time_to_debug;
	int					time_to_refactor;
	int					number_of_compiles_required;
	int					dongle_cooldown;
	const char			*scheduler;
};

struct s_heap
{
	t_coder				**items;
	int					size;
	int					capacity;
	int					is_edf;
};

struct s_sim
{
	t_config			config_file;
	long				start_time;
	long				next_seq;
	int					stop;
	pthread_t			monitor_tid;
	t_dongle			*dongles;
	t_coder				*coders;
	t_heap				*heap;
	pthread_mutex_t		queue_mutex;
	pthread_mutex_t		state_mutex;
	pthread_mutex_t		log_mutex;
	pthread_cond_t		cond;
};

struct s_coder
{
	int					id;
	pthread_t			tid;
	t_dongle			*left;
	t_dongle			*right;
	long				last_compile_start;
	long				arrival_seq;
	int					compiles_done;
	pthread_mutex_t		state_mutex;
	t_sim				*sim;
};

int		parse_config(char **argv, t_config *config_file);
int		parse_pos_int(const char *str, int *out, int allow_zero);
long	get_time_ms(void);
int		init_sync_primitives(t_sim *sim);
int		sim_init(t_sim *sim, t_config *config_file);
void	destroy_dongles_partial(t_dongle *dongles, int count);
int		init_dongles(t_sim *sim);
void	destroy_coders_partial(t_coder *coders, int count);
int		init_coders(t_sim *sim);
int		init_one_coder(t_sim *sim, int i, int n);
int		is_stopped(t_sim *sim);
int		wait_for_my_turn(t_coder *coder);
int		start_threads(t_sim *sim);
void	join_coders(t_sim *sim, int count);
void	set_stop_and_broadcast(t_sim *sim);
void	*coder_routine(void *arg);
void	*monitor_routine(void *arg);
void	destroy_sync_primitives(t_sim *sim);
void	cleanup_sim(t_sim *sim);
int		run_simulation(t_sim *sim);
void	log_event(t_sim *sim, int coder_id, const char *msg);
void	debug_step(t_coder *coder);
void	compile_step(t_coder *coder);
void	refactor_step(t_coder *coder);
int		heap_push(t_heap *heap, t_coder *coder);
t_coder	*heap_pop(t_heap *heap);
int		dongle_is_free(t_dongle *dongle);
t_coder	*heap_peek(t_heap *heap);
t_heap	*heap_init(int capacity, int is_edf);
void	heap_destroy(t_heap *heap);
void	take_dongle(t_coder *coder, t_dongle *dongle);
int		try_lock_dongles(t_coder *coder);
void	wait_cond_slice(t_sim *sim, pthread_mutex_t *mutex);
void	put_dongle(t_coder *coder, t_dongle *dongle);
void	release_dongles(t_coder *coder);
void	log_burnout(t_sim *sim, int coder_id);
int		check_all_done(t_sim *sim);
int		check_any_burnout(t_sim *sim);
int		has_priority(t_heap *heap, t_coder *a, t_coder *b);
void	sift_up(t_heap *heap, int i);
void	swap_coders(t_heap *heap, int a, int b);
int		get_compiles_done(t_coder *coder);
void	sift_down(t_heap *heap, int i);

#endif