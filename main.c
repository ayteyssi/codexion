/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ayteyssi <ayteyssi@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/11 17:33:30 by ayteyssi          #+#    #+#             */
/*   Updated: 2026/07/20 14:22:09 by ayteyssi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"
#include <unistd.h>
#include <stdlib.h>
#include <string.h>

static char	*thread_creation_error(pthread_t *threads, t_hub *hub, int i)
{
	pthread_mutex_lock(&hub->count_mutex);
	hub->uneven_start_count = hub->params->number_of_coders / 2;
	pthread_mutex_unlock(&hub->count_mutex);
	pthread_mutex_lock(&hub->burnout_mutex);
	hub->burnout = 1;
	pthread_cond_broadcast(&hub->start_signal);
	pthread_mutex_unlock(&hub->burnout_mutex);
	while (--i > 0)
		pthread_join(threads[i], NULL);
	free(threads);
	return ("Thread creation error.\n");
}

static char	*run_program(t_hub *hub)
{
	pthread_t	*threads;
	int			i;

	threads = malloc(sizeof(pthread_t) * (hub->params->number_of_coders + 1));
	if (!threads)
		return ("Memory error.\n");
	i = 1;
	while (i < hub->params->number_of_coders + 1)
	{
		if (pthread_create(&threads[i], NULL,
				&coder_routine, &hub->coders[i - 1]) != 0)
			return (thread_creation_error(threads, hub, i));
		i++;
	}
	if (pthread_create(&threads[0], NULL, &routine_monitor, hub->coders) != 0)
		return (thread_creation_error(threads, hub, i));
	while (--i > -1)
		pthread_join(threads[i], NULL);
	free(threads);
	return (0);
}

int	main(int ac, char **av)
{
	t_hub		*hub;
	t_params	params;
	char		*error_msg;

	error_msg = get_params(ac, &av[1], &params);
	if (error_msg != NULL)
	{
		write(2, error_msg, strlen(error_msg));
		return (0);
	}
	hub = init_hub(&params);
	if (!hub)
	{
		write(2, "Memory error.\n", 13);
		return (0);
	}
	error_msg = run_program(hub);
	if (error_msg != NULL)
		write(2, error_msg, strlen(error_msg));
	free_hub(hub);
	return (0);
}
