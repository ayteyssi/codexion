/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   codexion.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ayteyssi <ayteyssi@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/11 17:05:19 by ayteyssi          #+#    #+#             */
/*   Updated: 2026/06/24 04:08:54 by ayteyssi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CODEXION_H
# define CODEXION_H

# include <pthread.h>
# include <sys/time.h>

struct s_dongle;
typedef struct s_dongle	t_dongle;
struct s_coder;
typedef struct s_coder	t_coder;

typedef struct s_params
{
	int		number_of_coders;
	int		time_to_burnout;
	int		time_to_compile;
	int		time_to_debug;
	int		time_to_refactor;
	int		number_of_compiles_required;
	int		dongle_cooldown;
	void	(*scheduler)(t_coder*);
}	t_params;

typedef struct s_dongle
{
	struct timeval	last_use;
	pthread_mutex_t	mutex;
}	t_dongle;

typedef struct s_heap_node
{
	int					id;
	pthread_mutex_t		mutex;
	struct s_heap_node	*next;
}	t_heap_node;


struct s_hub;
typedef struct s_hub	t_hub;

/*  finished is set on 1 by the thread itself if it finished its tasks
	and set to 2 by the monitor thread if deadline has been reached by the coder */
typedef struct s_coder
{
	int				id;
	t_hub			*hub;
	pthread_mutex_t	mutex;
	t_heap_node		*node;
	struct timeval	last_compile;
	t_dongle		*left_dongle;
	t_dongle		*right_dongle;
	int				finished;
}	t_coder;

typedef struct s_hub
{
	t_dongle		*dongles;
	t_coder			*coders;
	t_params		*params;
	int				*heap;
	pthread_mutex_t	heap_mutex;
	struct timeval	program_start;
	int				burnout;
	pthread_mutex_t	burnout_mutex;
	int				monitor_ready;
	pthread_cond_t	signal;
}	t_hub;


void	get_params(char **args, t_params *params);
t_hub	*init_hub(t_params *params);
void	*routine(void *data);
void	codexion_print(t_coder *coder, char *msg);
int		wait(t_coder *coder, int time_to_wait);
void	*routine_monitor(void *data);
int		take_dongles(t_coder *coder);
void	release_dongles(t_coder *coder);
void	fifo(t_coder *coder);
void	edf(t_coder *coder);

#endif
