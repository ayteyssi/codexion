/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   codexion.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ayteyssi <ayteyssi@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/11 17:05:19 by ayteyssi          #+#    #+#             */
/*   Updated: 2026/07/12 02:55:07 by ayteyssi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CODEXION_H
# define CODEXION_H

# include <pthread.h>
# include <sys/time.h>

struct					s_coder;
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

struct					s_hub;
typedef struct s_hub	t_hub;

/*  finished is set on 1 by the thread itself if it finished its tasks
	and set to 2 by the monitor thread if deadline has been reached by the coder */
typedef struct s_coder
{
	int				id;
	t_hub			*hub;
	pthread_mutex_t	mutex;
	struct timeval	last_compile;
	t_dongle		*left_dongle;
	t_dongle		*right_dongle;
	int				finished;
	t_coder			*heap_next;
}	t_coder;

typedef struct s_hub
{
	t_dongle		*dongles;
	t_coder			*coders;
	t_params		*params;
	t_coder			*heap;
	pthread_mutex_t	heap_mutex;
	struct timeval	program_start;
	int				burnout;
	pthread_mutex_t	burnout_mutex;
	int				monitor_ready;
	pthread_cond_t	signal;
}	t_hub;

char	*get_params(int ac, char **args, t_params *params);
t_hub	*init_hub(t_params *params);
void	*routine(void *data);
void	codexion_print(t_coder *coder, char *msg);
int		wait(t_hub *hub, int time_to_wait);
void	*routine_monitor(void *data);
int		take_dongles(t_coder *coder);
void	release_dongles(t_coder *coder);
void	fifo(t_coder *coder);
void	edf(t_coder *coder);
int		find_coders(t_coder *coder);
int		wait_dongle(t_dongle *dongle, t_hub *hub);
void	out_queue(t_coder *coder);

#endif
