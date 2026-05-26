/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ayteyssi <ayteyssi@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/11 17:33:30 by ayteyssi          #+#    #+#             */
/*   Updated: 2026/05/26 18:04:39 by ayteyssi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"
#include <unistd.h>
#include <stdlib.h>

void	*free_coders(t_coder **coders)
{
	t_coder	*coder;
	t_coder	*prev_coder;

	coder = *coders;
	if (coder->prev != NULL)
		coder->prev->next = NULL;
	while (coder->next)
	{
		prev_coder = coder;
		coder = coder->next;
		free(prev_coder);
	}
	free(coder);
	return (NULL);
}

void	codexion_print(t_coder *coder, char *msg)
{
	static pthread_mutex_t	mutex = PTHREAD_MUTEX_INITIALIZER;
	struct timeval			time_now;
	unsigned long int		timestamp;

	gettimeofday(&time_now, NULL);
	timestamp = (time_now.tv_sec - coder->hub->program_start.tv_sec) * 1000UL
		+ (time_now.tv_usec - coder->hub->program_start.tv_usec) / 1000UL;
	pthread_mutex_lock(&mutex);
	printf("%lu %i %s\n", timestamp, coder->id, msg);
	pthread_mutex_unlock(&mutex);
}

int	run_program(t_hub *hub)
{
	t_coder		*coder;
	pthread_t	*threads;
	int			i;

	threads = malloc(hub->params->number_of_coders);
	if (!threads)
		return (1);
	i = 0;
	coder = hub->coders;
	gettimeofday(&hub->program_start, NULL);
	while (coder->id != 1)
	{
		if (pthread_create(&threads[i++], NULL, &routine, coder) != 0)
			return (2);
		coder = coder->next;
	}
	while (--i < -1)
		pthread_join(threads[i], NULL);
	free(threads);
	return (0);
}

int	main(int ac, char **av)
{
	t_hub		*hub;
	t_params	params;
	int			program_result;

	get_params(&av[1], &params);
	hub = init_hub(&params);
	if (!hub)
	{
		write(2, "Memory error.", 13);
		return (NULL);
	}
	program_result = run_program(hub);
	if (program_result == 1)
		write(2, "Memory error.", 32);
	else if (program_result == 2)
		write(2, "Thread creation error.", 22);
	free_coders(hub->coders);
	free(hub->dongles);
	free(hub);
}
