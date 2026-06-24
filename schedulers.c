/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   schedulers.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ayteyssi <ayteyssi@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/19 06:14:40 by ayteyssi          #+#    #+#             */
/*   Updated: 2026/06/24 04:28:17 by ayteyssi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

#include <stdio.h>
void	fifo(t_coder *coder)
{
	t_heap_node	*node;

	pthread_mutex_lock(&coder->hub->heap_mutex);
	node = coder->hub->heap;
	pthread_mutex_lock(&node->mutex);
	while (node->next)
	{
		pthread_mutex_unlock(&node->mutex);
		node = node->next;
		pthread_mutex_lock(&node->mutex);
	}
	node->next = coder->node;
	pthread_mutex_unlock(&node->mutex);
	pthread_mutex_unlock(&coder->hub->heap_mutex);
}

void	edf(t_coder *coder)
{
	(void)coder;
}
