/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   codexion.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eamaral- <eamaral-@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/10 15:01:51 by eamaral-          #+#    #+#             */
/*   Updated: 2026/12/16 15:07:48 by eamaral-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CODEXION_H
# define CODEXION_H
# define HEAP_CAP 2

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
	NEGATIVE_ERROR,
	ZERO_ERROR,
	MAX_INT_ERROR,
	NON_DIGIT_ERROR,
	ARGC_ERROR,
	SCHEDULER_ERROR,
	MALLOC_ERROR,
	MUTEX_ERROR,
	THREAD_ERROR
}	t_error;

typedef enum e_scheduler
{
	FIFO,
	EDF
}	t_scheduler;

typedef struct s_sim	t_sim;
typedef struct s_dongle	t_dongle;
typedef struct s_coder	t_coder;

typedef struct s_heap
{
	t_coder	*items[HEAP_CAP];
	int		size;
}	t_heap;

struct s_dongle
{
	pthread_mutex_t	mutex;
	pthread_cond_t	cond;
	int				taken;
	long			free_at;
	t_heap			queue;
};

struct s_coder
{
	int			id;
	pthread_t	thread;
	t_sim		*sim;
	t_dongle	*first_dongle;
	t_dongle	*second_dongle;
	long		last_compile_start;
	long		compiles_done;
	long		ticket;
	long		deadline;
};

struct s_sim
{
	int				number_of_coders;
	int				time_to_burnout;
	int				time_to_compile;
	int				time_to_debug;
	int				time_to_refactor;
	int				compiles_required;
	int				dongle_cooldown;
	t_scheduler		scheduler;
	long			start_time;
	long			next_ticket;
	int				stop;
	pthread_mutex_t	log_mutex;
	pthread_mutex_t	state_mutex;
	int				log_inited;
	int				state_inited;
	int				dongles_inited;
	t_dongle		*dongles;
	t_coder			*coders;
	pthread_t		monitor_thread;
	t_heap			heap;
};

int		print_error(t_error error);
t_error	parse_args(int argc, char **argv, t_sim *sim);
long	get_time_in_ms(void);
int		is_stopped(t_sim *sim);
void	log_state(t_sim *sim, int id, const char *msg);
void	log_burnout(t_sim *sim, int id);
t_error	init_sim(t_sim *sim);
void	assign_dongles(t_sim *sim);
void	init_deadlines(t_sim *sim);
void	cleanup_sim(t_sim *sim);
t_error	run_simulation(t_sim *sim);
void	*coder_routine(void *arg);
t_error	init_dongles(t_sim *sim);
int		acquire_dongle(t_coder *coder, t_dongle *dongle);
void	release_dongle(t_coder *coder, t_dongle *dongle);
void	wait_for_dongle(t_dongle *dongle, t_coder *coder);
int		take_dongles(t_coder *coder);
void	release_dongles(t_coder *coder);
void	*monitor_routine(void *arg);
void	request_stop(t_sim *sim);
int		is_better(t_coder *a, t_coder *b, t_scheduler mode);
int		dongle_is_available(t_dongle *dongle, t_coder *coder);
int		heap_push(t_heap *h, t_coder *c, t_scheduler mode);
t_coder	*heap_pop(t_heap *h, t_scheduler mode);
void	heap_remove(t_heap *h, t_coder *c, t_scheduler mode);
t_coder	*heap_peek(t_heap *h);
void	heap_sift_up(t_heap *h, int i, t_scheduler mode);
void	heap_sift_down(t_heap *h, int i, t_scheduler mode);

#endif