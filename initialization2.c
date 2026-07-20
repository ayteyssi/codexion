/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   initialization2.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ayteyssi <ayteyssi@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/12 15:54:27 by ayteyssi          #+#    #+#             */
/*   Updated: 2026/07/20 14:26:38 by ayteyssi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"
#include <stdlib.h>

int	hub_inits2(t_hub *hub)
{
	if (pthread_cond_init(&hub->burnout_signal, NULL))
	{
		pthread_mutex_destroy(&hub->burnout_mutex);
		pthread_mutex_destroy(&hub->count_mutex);
		pthread_mutex_destroy(&hub->heap_mutex);
		return (1);
	}
	if (pthread_cond_init(&hub->start_signal, NULL))
	{
		pthread_mutex_destroy(&hub->burnout_mutex);
		pthread_mutex_destroy(&hub->count_mutex);
		pthread_mutex_destroy(&hub->heap_mutex);
		pthread_cond_destroy(&hub->burnout_signal);
		return (1);
	}
	return (0);
}

int	hub_inits(t_hub *hub)
{
	if (pthread_mutex_init(&hub->heap_mutex, NULL) != 0)
		return (1);
	if (pthread_mutex_init(&hub->count_mutex, NULL))
	{
		pthread_mutex_destroy(&hub->heap_mutex);
		return (1);
	}
	if (pthread_mutex_init(&hub->burnout_mutex, NULL))
	{
		pthread_mutex_destroy(&hub->count_mutex);
		pthread_mutex_destroy(&hub->heap_mutex);
		return (1);
	}
	return (hub_inits2(hub));
}

void	*free_hub(t_hub *hub)
{
	int	i;

	pthread_mutex_destroy(&hub->burnout_mutex);
	pthread_mutex_destroy(&hub->count_mutex);
	pthread_mutex_destroy(&hub->heap_mutex);
	pthread_cond_destroy(&hub->burnout_signal);
	i = 0;
	if (hub->coders)
	{
		while (i < hub->params->number_of_coders)
			pthread_mutex_destroy(&hub->coders[i++].mutex);
		free(hub->coders);
	}
	i = 0;
	if (hub->dongles)
	{
		while (i < hub->params->number_of_coders)
			pthread_mutex_destroy(&hub->dongles[i++].mutex);
		free(hub->dongles);
	}
	free(hub);
	return (NULL);
}
