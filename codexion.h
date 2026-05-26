/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   codexion.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ayteyssi <ayteyssi@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/11 17:05:19 by ayteyssi          #+#    #+#             */
/*   Updated: 2026/05/26 17:20:38 by ayteyssi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CODEXION_H
# define CODEXION_H

# include <pthread.h>
# include <sys/time.h>

typedef struct s_params
{
	int	number_of_coders;
	int	time_to_burnout;
	int	time_to_compile;
	int	time_to_debug;
	int	time_to_refactor;
	int	number_of_compiles_required;
	int	dongle_cooldown;
	void			*scheduler;
}	t_params;

typedef struct s_dongle
{
	int	last_use;
	pthread_mutex_t	last_use_mutex;
	int				heap[2];
}	t_dongle;

typedef struct s_coder
{
	int				id;
	t_hub			*hub;
	struct timeval	last_compile;
	t_coder			*prev;
	t_coder			*next;
	/* cond ? */
}	t_coder;

typedef struct s_hub
{
	t_dongle		*dongles;
	t_coder			**coders;
	t_params		*params;
	struct timeval	program_start;
	char			burnout;
}	t_hub;


void	get_params(char **args, t_params *params);
t_hub	*init_hub(t_params *params);
void	*free_coders(t_coder **coders);
void	*routine(t_coder *coder);

#endif
