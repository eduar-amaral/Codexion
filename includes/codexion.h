/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   codexion.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eamaral- <eamaral-@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 18:30:57 by eamaral-          #+#    #+#             */
/*   Updated: 2026/12/17 22:18:47 by eamaral-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CODEXION_H
# define CODEXION_H

# include <stdio.h>
# include <stdlib.h>
# include <string.h>
# include <limits.h>
# include <pthread.h>
# include <sys/time.h>
# include <time.h>
# include <unistd.h>

typedef enum e_error
{
	NO_ERROR,
	ARGC_ERROR,
	CODERS_LIMIT_ERROR,
	NON_DIGIT_ERROR,
	NEGATIVE_ERROR,
	ZERO_ERROR,
	MAX_INT_ERROR,
	SCHEDULER_ERROR,
	MALLOC_CODERS_ERROR,
	MALLOC_DONGLES_ERROR,
	MALLOC_HEAP_ERROR,
	MUTEX_LOG_ERROR,
	MUTEX_STATE_ERROR,
	MUTEX_DONGLE_ERROR,
	MUTEX_SCHEDULER_ERROR,
	COND_SCHEDULER_ERROR,
	THREAD_CODER_ERROR,
	THREAD_MONITOR_ERROR
}	t_error;

typedef enum e_scheduler
{
	FIFO,
	EDF
}	t_scheduler;

typedef struct s_sim		t_sim;
typedef struct s_dongle		t_dongle;
typedef struct s_coder		t_coder;

typedef struct s_config
{
	int				number_of_coders;
	int				time_to_burnout;
	int				time_to_compile;
	int				time_to_debug;
	int				time_to_refactor;
	int				compiles_required;
	int				dongle_cooldown;
	t_scheduler		scheduler;
}	t_config;

typedef struct s_runtime
{
	long	start_time;
	long	next_ticket;
	int		stop;
	t_error	error;
}	t_runtime;

typedef struct s_sync
{
	pthread_mutex_t	log_mutex;
	pthread_mutex_t	state_mutex;
	pthread_mutex_t	scheduler_mutex;
	pthread_cond_t	scheduler_cond;
	int				log_inited;
	int				state_inited;
	int				scheduler_mutex_initialized;
	int				scheduler_cond_initialized;
}	t_sync;

typedef struct s_progress
{
	long	last_compile_start;
	long	compiles_done;
}	t_progress;

typedef struct s_request
{
	long	ticket;
	long	deadline;
	int		waiting;
	int		granted;
}	t_request;

typedef struct s_dongle_pair
{
	t_dongle	*first;
	t_dongle	*second;
}	t_dongle_pair;

struct s_coder
{
	int				id;
	pthread_t		thread;
	t_sim			*sim;
	t_dongle_pair	dongles;
	t_progress		progress;
	t_request		request;
};

typedef struct s_heap
{
	t_coder	**items;
	int		size;
	int		capacity;
}	t_heap;

struct s_dongle
{
	pthread_mutex_t	mutex;
	int				taken;
	long			free_at;
};

typedef struct s_resources
{
	t_dongle	*dongles;
	t_coder		*coders;
	t_heap		heap;
	int			dongles_inited;
}	t_resources;

typedef struct s_threads
{
	pthread_t	monitor;
}	t_threads;

struct s_sim
{
	t_config		config;
	t_runtime		runtime;
	t_sync			sync;
	t_resources		resources;
	t_threads		threads;
};

int		print_error(t_error error, const char *argument);
t_error	parse_args(int argc, char **argv, t_sim *sim,
			const char **error_arg);
long	get_time_in_ms(void);
int		is_stopped(t_sim *sim);
void	log_state(t_sim *sim, int id, const char *msg);
int		log_stop(t_sim *sim, int burnout_id);
int		log_compile_start(t_coder *coder);

t_error	init_sim(t_sim *sim);
void	assign_dongles(t_sim *sim);
void	init_deadlines(t_sim *sim);
void	cleanup_sim(t_sim *sim);
t_error	run_simulation(t_sim *sim);
t_error	init_dongles(t_sim *sim);

void	*coder_routine(void *arg);
void	*monitor_routine(void *arg);
void	request_stop(t_sim *sim);
long	get_compiles_done(t_coder *coder);

void	release_dongle(t_coder *coder, t_dongle *dongle);
void	release_dongles(t_coder *coder);
int		take_dongles(t_coder *coder);
int		take_single(t_coder *coder);

int		queue_request(t_coder *coder);
int		is_better(t_coder *a, t_coder *b, t_scheduler mode);
int		heap_push(t_heap *heap, t_coder *coder, t_scheduler mode);
void	heap_remove(t_heap *heap, t_coder *coder, t_scheduler mode);
void	heap_sift_up(t_heap *heap, int index, t_scheduler mode);
void	heap_sift_down(t_heap *heap, int index, t_scheduler mode);

void	scheduler_dispatch(t_sim *sim);
void	scheduler_wait(t_sim *sim);

#endif
