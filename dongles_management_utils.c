/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dongles_management_utils.c                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ayteyssi <ayteyssi@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/30 00:18:34 by ayteyssi          #+#    #+#             */
/*   Updated: 2026/07/12 13:51:32 by ayteyssi         ###   ########.fr       */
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

	pthread_mutex_lock(&coder->hub->heap_mutex);
	node = coder->hub->heap;
	if (node->id == coder->id)
		coder->hub->heap = node->heap_next;
	else
	{
		while (node->heap_next->id != coder->id)
			node = node->heap_next;
		node->heap_next = node->heap_next->heap_next;
	}
	pthread_mutex_unlock(&coder->hub->heap_mutex);
	coder->heap_next = NULL;
}

int	find_coders(t_coder *coder)
{
	t_coder		*node;
	int			left_coder;
	int			right_coder;

	if (coder->id == 1)
		left_coder = coder->hub->params->number_of_coders;
	else
		left_coder = coder->id - 1;
	right_coder = (coder->id + 1) % coder->hub->params->number_of_coders + 1;
	pthread_mutex_lock(&coder->hub->heap_mutex);
	node = coder->hub->heap;
	while (node && node->id != coder->id)
	{
		if (node->id == left_coder || node->id == right_coder)
		{
			pthread_mutex_unlock(&coder->hub->heap_mutex);
			return (1);
		}
		node = node->heap_next;
	}
	pthread_mutex_unlock(&coder->hub->heap_mutex);
	return (0);
}
