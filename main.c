/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ayteyssi <ayteyssi@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/11 17:33:30 by ayteyssi          #+#    #+#             */
/*   Updated: 2026/07/12 13:32:37 by ayteyssi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"
#include <unistd.h>
#include <stdlib.h>

int	ft_strlen(char *str)
{
	int	i;

	i = 0;
	while (str[i])
		i++;
	return (i);
}

int	run_program(t_hub *hub)
{
	pthread_t	*threads;
	int			i;

	threads = malloc(sizeof(pthread_t) * (hub->params->number_of_coders + 1));
	if (!threads)
		return (1);
	i = 1;
	while (i < hub->params->number_of_coders + 1)
	{
		if (pthread_create(&threads[i], NULL, &routine, &hub->coders[i - 1]) != 0)
		{
			/* Arrêter les threads */
			free(threads);
			return (2);
		}
		i++;
	}
	pthread_create(&threads[0], NULL, &routine_monitor, hub->coders);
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
	int			program_result;

	(void)ac;
	error_msg = get_params(ac, &av[1], &params);
	if (error_msg != NULL)
	{
		write(2, error_msg, ft_strlen(error_msg));
		return (0);
	}
	hub = init_hub(&params);
	if (!hub)
	{
		write(2, "Memory error.", 13);
		return (0);
	}
	program_result = run_program(hub);
	if (program_result == 1) // utiliser error_msg
		write(2, "Memory error.", 13);
	else if (program_result == 2)
		write(2, "Thread creation error.", 22);
	free(hub->coders);
	free(hub->dongles);
	free(hub);
}
