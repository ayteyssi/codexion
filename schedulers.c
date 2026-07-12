/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   schedulers.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ayteyssi <ayteyssi@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/19 06:14:40 by ayteyssi          #+#    #+#             */
/*   Updated: 2026/07/12 02:50:49 by ayteyssi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

void	fifo(t_coder *coder)
{
	t_coder	*node;

	node = coder->hub->heap;
	while (node->heap_next)
		node = node->heap_next;
	node->heap_next = coder;
}

/* les 2 à sophistiquer ? */

int	edf_insert(t_coder *current_coder, t_coder *heap_coder)
{
	struct timeval	current_coder_time;
	struct timeval	heap_coder_time;

	pthread_mutex_lock(&current_coder->mutex); // pas besoin de lock ?
	current_coder_time = current_coder->last_compile;
	pthread_mutex_unlock(&current_coder->mutex);
	pthread_mutex_lock(&heap_coder->mutex);
	heap_coder_time = heap_coder->last_compile;
	pthread_mutex_unlock(&heap_coder->mutex);
	if (current_coder_time.tv_sec < heap_coder_time.tv_sec)
		return (1);
	else if (current_coder_time.tv_sec == heap_coder_time.tv_sec)
	{
		if (current_coder_time.tv_usec < heap_coder_time.tv_usec)
			return (1);
	}
	return (0);
}

void	edf(t_coder *coder)
{
	t_coder	*node;
	t_coder	*prev;

	prev = NULL;
	node = coder->hub->heap;
	while (node->heap_next)
	{
		if (edf_insert(coder, node))
			break ;
		prev = node;
		node = node->heap_next;
	}
	if (!prev)
		coder->hub->heap = coder;
	else
		prev->heap_next = coder;
	coder->heap_next = node;
}
