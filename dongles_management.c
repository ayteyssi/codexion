/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dongles_management.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ayteyssi <ayteyssi@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/19 11:32:53 by ayteyssi          #+#    #+#             */
/*   Updated: 2026/06/24 04:22:12 by ayteyssi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

void	release_dongles(t_coder *coder)
{
	gettimeofday(&coder->left_dongle->last_use, NULL);
	gettimeofday(&coder->right_dongle->last_use, NULL);
	pthread_mutex_unlock(&coder->left_dongle->mutex);
	pthread_mutex_unlock(&coder->right_dongle->mutex);
}

int	queue(t_coder *coder)
{
	int	left_coder;
	int	right_coder;

	if (coder->id == 1)
		left_coder = coder->hub->params->number_of_coders;
	else
		left_coder = coder->id - 1;
	if (coder->id == coder->hub->params->number_of_coders)
		right_coder = 1;
	else
		right_coder = coder->id + 1;
}

int	take_dongles(t_coder *coder)
{
	pthread_mutex_lock(&coder->hub->heap_mutex);
	if (!coder->hub->heap)
		coder->hub->heap = coder->node;
	else
		coder->hub->params->scheduler(coder);
	pthread_mutex_unlock(&coder->hub->heap_mutex);
	if (queue == 1)
		return (1);
	pthread_mutex_lock(&coder->left_dongle->mutex);
	pthread_mutex_lock(&coder->right_dongle->mutex);
	pthread_mutex_lock(&coder->hub->burnout_mutex);
	if (!coder->hub->burnout)
	{
		codexion_print(coder, "has taken a dongle");
		codexion_print(coder, "has taken a dongle");
	}
	pthread_mutex_lock(&coder->hub->burnout_mutex);
	return (0);
}
