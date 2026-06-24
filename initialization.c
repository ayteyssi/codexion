/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   initialization.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ayteyssi <ayteyssi@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/25 19:06:19 by ayteyssi          #+#    #+#             */
/*   Updated: 2026/06/24 03:55:35 by ayteyssi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"
#include <stdlib.h>

int	init_coder(t_coder *coder, t_hub *hub)
{
	coder->node = malloc(sizeof(t_heap_node));
	if (!coder->node || pthread_mutex_init(&coder->mutex, NULL) != 0)
	{
		free(coder->node);
		return (0);
	}
	coder->node->id = coder->id;
	if (pthread_mutex_init(&coder->node->mutex, NULL) != 0)
	{
		free(coder->node);
		pthread_mutex_destroy(&coder->mutex);
		return (0);
	}
	coder->node->next = NULL;
	coder->hub = hub;
	coder->finished = -1;
	coder->left_dongle = &hub->dongles[coder->id - 1];
	if (hub->params->number_of_coders == 1)
		coder->right_dongle = NULL;
	else if (coder->id == hub->params->number_of_coders)
		coder->right_dongle = &hub->dongles[0];
	else
		coder->right_dongle = &hub->dongles[coder->id];
	return (1);
}

static t_coder	*init_coders(t_hub *hub)
{
	int		i;
	t_coder	*coders;

	i = 0;
	coders = malloc(sizeof(t_coder) * (hub->params->number_of_coders));
	if (!coders)
		return (NULL);
	while (i < hub->params->number_of_coders)
	{
		coders[i].id = i + 1;
		if (!init_coder(&coders[i++], hub))
		{
			/* destroy mutex (--i) */
			free(coders);
			return (NULL);
		}
	}
	return (coders);
}

static t_dongle	*init_dongles(t_params *params)
{
	int	i;
	t_dongle		*dongles;

	dongles = malloc(sizeof(t_dongle) * params->number_of_coders);
	if (!dongles)
		return (NULL);
	i = 0;
	while (i < params->number_of_coders)
	{
		dongles[i].last_use.tv_sec = 0;
		dongles[i].last_use.tv_usec = 0;
		if (pthread_mutex_init(&dongles[i].mutex, NULL) != 0)
		{
			free(dongles);
			return (NULL);
		}
		i++;
	}
	return (dongles);
}


t_hub	*init_hub(t_params *params)
{
	t_hub	*hub;
/* protect inits */
	hub = malloc(sizeof(t_hub));
	if (!hub)
		return (NULL);
	hub->heap = NULL;
	pthread_mutex_init(&hub->heap_mutex, NULL);
	hub->burnout = 0;
	pthread_mutex_init(&hub->burnout_mutex, NULL);
	hub->params = params;
	hub->monitor_ready = 0;
	pthread_cond_init(&hub->signal, NULL);
	hub->dongles = init_dongles(params);
	if (!hub->dongles)
	{
		free(hub->heap);
		free(hub);
		return (NULL);
	}
	hub->coders = init_coders(hub);
	if (!hub->coders)
	{
		free(hub->heap);
		free(hub->dongles);
		free(hub);
		return (NULL);
	}
	return (hub);
}
