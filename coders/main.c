/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ayteyssi <ayteyssi@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/02 15:11:06 by ayteyssi          #+#    #+#             */
/*   Updated: 2026/05/07 19:07:18 by ayteyssi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"
#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <unistd.h>

void	codexion_print(struct timeval program_start, int coder_id, char *msg)
{
	static pthread_mutex_t	mutex = PTHREAD_MUTEX_INITIALIZER;
	struct timeval			time_now;
	unsigned long int		timestamp;

	gettimeofday(&time_now, NULL);
	timestamp = (time_now.tv_sec * 1000) - (program_start.tv_sec * 1000)
		+ (time_now.tv_usec / 1000) - (program_start.tv_usec / 1000);
	pthread_mutex_lock(&mutex);
	printf("%lu %i %s\n", timestamp, coder_id, msg);
	pthread_mutex_unlock(&mutex);
}

void	*coder_task(void *data)
{
	unsigned int	rep;
	t_coder_infos	*infos;
	struct timeval	mesure;

	rep = 0;
	(void)mesure;
	infos = data;
	while (rep < infos->params.number_of_compiles_required)
	{
		codexion_print(infos->program_start, infos->id, "is compiling");
		usleep(infos->params.time_to_compile);
		codexion_print(infos->program_start, infos->id, "is debugging");
		usleep(infos->params.time_to_debug);
		codexion_print(infos->program_start, infos->id, "is refactoring");
		usleep(infos->params.time_to_refactor);
		rep++;
	}
	free(data);
	return (0);
}

int	main(int ac, char **av)
{
	t_params		params;
	t_coder_infos	*coder_infos;
	pthread_t		*coders;
	struct timeval	program_start;
	unsigned int	i;

	if (ac == 8)
		params = parse_args(&av[1]); /*add gestion d'erreur pour thread create et malloc*/
	else
		return (0);
	coders = malloc(sizeof(pthread_t) * params.number_of_coders);
	gettimeofday(&program_start, NULL);
	i = 0;
	coder_infos = NULL;
	while (i < params.number_of_coders)
	{
		coder_infos = malloc(sizeof(t_coder_infos));
		coder_infos->id = i + 1;
		coder_infos->params = params;
		coder_infos->program_start = program_start;
		pthread_create(&coders[i], NULL, &coder_task, coder_infos);
		i++;
	}
	i = 0;
	while (i < params.number_of_coders)
		pthread_join(coders[i++], NULL);
	free(coders);
	return (0);
}
