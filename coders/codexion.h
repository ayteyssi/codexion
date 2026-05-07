/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   codexion.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ayteyssi <ayteyssi@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/02 17:03:38 by ayteyssi          #+#    #+#             */
/*   Updated: 2026/05/07 20:32:22 by ayteyssi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CODEXION_H
# define CODEXION_H

# include <pthread.h>
# include <sys/time.h>

typedef struct s_params
{
	unsigned int	number_of_coders;
	unsigned int	time_to_burnout;
	unsigned int	time_to_compile;
	unsigned int	time_to_debug;
	unsigned int	time_to_refactor;
	unsigned int	number_of_compiles_required;
	unsigned int	dongle_cooldown;
	void			*scheduler;
}	t_params;

typedef struct s_dongle
{
	pthread_mutex_t	mutex;
	unsigned int	last_use;
	pthread_t		heap[2];
}	t_dongle;

typedef struct s_coder_infos
{
	int				id;
	t_params		params;
	struct timeval	program_start;
}	t_coder_infos;

typedef struct s_hub
{
	pthread_t		*coders;
	t_dongle		*dongles;
	t_params		params;
}	t_hub;

t_params	parse_args(char **args);

#endif
