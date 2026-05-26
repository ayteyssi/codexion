/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   initialization.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ayteyssi <ayteyssi@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/25 19:06:19 by ayteyssi          #+#    #+#             */
/*   Updated: 2026/05/26 17:51:00 by ayteyssi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static t_coder	*init_coder(t_hub *hub, int id)
{
	t_coder	*coder;

	coder = malloc(sizeof(t_coder));
	if (!coder)
		return (NULL);
	coder->hub = hub;
	coder->id = id;
	coder->last_compile = hub->program_start;
	coder->next = NULL;
	coder->prev = NULL;
	return (coder);
}

static t_coder	*init_coders(t_hub *hub)
{
	int		id;
	t_coder	*coders;
	t_coder	*coder;

	id = 1;
	coder = init_coder(hub, id++);
	if (!coder)
		return (NULL);
	coders = coder;
	while (id < hub->params->number_of_coders)
	{
		coder->next = init_coder(hub, id++);
		if (!coder->next)
		{
			free_coders(&coders);
			return (NULL);
		}
		coder->next->prev = coder;
		coder = coder->next;
	}
	coders->prev = coder;
	coder->next = coders;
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
		dongles[i];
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
	hub->burnout = 0;
	hub->dongles = init_dongles(params);
	if (!hub->dongles)
	{
		free(hub);
		return (NULL);
	}
	hub->coders = init_coders(hub);
	if (!hub->coders)
	{
		free(hub->dongles);
		free(hub);
		return (NULL);
	}
	return (hub);
}
