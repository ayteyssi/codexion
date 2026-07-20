/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   initialization.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ayteyssi <ayteyssi@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/25 19:06:19 by ayteyssi          #+#    #+#             */
/*   Updated: 2026/07/19 15:37:54 by ayteyssi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"
#include <stdlib.h>

static void	init_neighbors(t_coder *coder, t_params *params)
{
	if (coder->id == 1)
		coder->neighbors[1] = params->number_of_coders;
	else
		coder->neighbors[1] = coder->id - 1;
	coder->neighbors[2] = (coder->id + 1) % (params->number_of_coders + 1);
	if (coder->neighbors[2] == 0)
		coder->neighbors[2]++;
	if (coder->neighbors[1] == 1)
		coder->neighbors[0] = params->number_of_coders;
	else
		coder->neighbors[0] = coder->neighbors[1] - 1;
	coder->neighbors[3] = (coder->neighbors[2] + 1)
		% (params->number_of_coders + 1);
	if (coder->neighbors[3] == 0)
		coder->neighbors[3]++;
}

static int	init_coder(t_coder *coder, t_hub *hub)
{
	if (pthread_mutex_init(&coder->mutex, NULL) != 0)
		return (0);
	coder->heap_next = NULL;
	coder->hub = hub;
	coder->finished = -1;
	coder->left_dongle = &hub->dongles[coder->id - 1];
	init_neighbors(coder, hub->params);
	if (hub->params->number_of_coders == 1)
		coder->right_dongle = NULL;
	else
	{
		coder->right_dongle
			= &hub->dongles[coder->id % hub->params->number_of_coders];
	}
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
			while (--i > -1)
				pthread_mutex_destroy(&coders[i].mutex);
			free(coders);
			return (NULL);
		}
	}
	return (coders);
}

static t_dongle	*init_dongles(t_params *params)
{
	int				i;
	t_dongle		*dongles;

	dongles = malloc(sizeof(t_dongle) * params->number_of_coders);
	if (!dongles)
		return (NULL);
	i = 0;
	while (i < params->number_of_coders)
	{
		dongles[i].last_use.tv_sec = -1;
		dongles[i].last_use.tv_usec = -1;
		if (pthread_mutex_init(&dongles[i].mutex, NULL) != 0)
		{
			while (--i > -1)
				pthread_mutex_destroy(&dongles[i].mutex);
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

	hub = malloc(sizeof(t_hub));
	if (!hub)
		return (NULL);
	hub->heap = NULL;
	hub->coders = NULL;
	hub->dongles = NULL;
	hub->burnout = -1;
	hub->uneven_start_count = 0;
	hub->params = params;
	if (hub_inits(hub) != 0)
	{
		free(hub);
		return (NULL);
	}
	hub->dongles = init_dongles(params);
	if (!hub->dongles)
		return (free_hub(hub));
	hub->coders = init_coders(hub);
	if (!hub->coders)
		return (free_hub(hub));
	return (hub);
}
