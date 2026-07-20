/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dongles_management_utils.c                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ayteyssi <ayteyssi@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/30 00:18:34 by ayteyssi          #+#    #+#             */
/*   Updated: 2026/07/18 23:18:56 by ayteyssi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

int	wait_dongle(t_dongle *dongle, t_hub *hub)
{
	int				time_to_wait;
	struct timeval	time_now;

	if (dongle->last_use.tv_sec == -1)
		return (0);
	gettimeofday(&time_now, NULL);
	time_to_wait = (dongle->last_use.tv_sec * 1000
			+ dongle->last_use.tv_usec / 1000);
	time_to_wait -= time_now.tv_sec * 1000 + time_now.tv_usec / 1000;
	time_to_wait += hub->params->dongle_cooldown;
	pthread_mutex_lock(&hub->burnout_mutex);
	return (wait(hub, time_to_wait));
}

void	out_queue(t_coder *coder)
{
	t_coder	*node;

	node = coder->hub->heap;
	if (node->id == coder->id)
		coder->hub->heap = node->heap_next;
	else
	{
		while (node->heap_next->id != coder->id)
			node = node->heap_next;
		node->heap_next = node->heap_next->heap_next;
	}
	coder->heap_next = NULL;
}

int	find_coders(t_coder *coder)
{
	t_coder		*node;
	int			left_off;
	int			right_off;

	left_off = 0;
	right_off = 0;
	pthread_mutex_lock(&coder->hub->heap_mutex);
	node = coder->hub->heap;
	while (node && node->id != coder->id)
	{
		if (node->id == coder->neighbors[0])
			left_off = 1;
		if (node->id == coder->neighbors[3])
			right_off = 1;
		if ((node->id == coder->neighbors[1] && !left_off)
			|| (node->id == coder->neighbors[2] && !right_off))
		{
			pthread_mutex_unlock(&coder->hub->heap_mutex);
			return (1);
		}
		node = node->heap_next;
	}
	pthread_mutex_unlock(&coder->hub->heap_mutex);
	return (0);
}
