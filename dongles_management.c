/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dongles_management.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ayteyssi <ayteyssi@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/19 11:32:53 by ayteyssi          #+#    #+#             */
/*   Updated: 2026/07/20 13:58:36 by ayteyssi         ###   ########.fr       */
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

static int	error_release_dongles(t_dongle *dongle,
	pthread_mutex_t *already_locked)
{
	if (already_locked)
		pthread_mutex_unlock(already_locked);
	pthread_mutex_unlock(&dongle->mutex);
	return (1);
}

static int	take_dongle(t_coder *coder, t_dongle *dongle,
				pthread_mutex_t *already_locked)
{
	if (!dongle)
	{
		if (already_locked)
			pthread_mutex_unlock(already_locked);
		return (1);
	}
	if (find_coders(coder))
	{
		if (already_locked)
			pthread_mutex_unlock(already_locked);
		return (1);
	}
	pthread_mutex_lock(&dongle->mutex);
	if (find_coders(coder))
		return (error_release_dongles(dongle, already_locked));
	if (wait_dongle(dongle, coder->hub) == 1)
		return (error_release_dongles(dongle, already_locked));
	if (find_coders(coder))
		return (error_release_dongles(dongle, already_locked));
	return (0);
}

static int	queue(t_coder *coder)
{
	while (1)
	{
		if (take_dongle(coder, coder->left_dongle, NULL) == 1
			|| take_dongle(coder, coder->right_dongle,
				&coder->left_dongle->mutex) == 1)
		{
			pthread_mutex_lock(&coder->hub->burnout_mutex);
			if (wait(coder->hub, coder->hub->params->dongle_cooldown
					+ coder->hub->params->time_to_compile))
				return (1);
		}
		else
			break ;
	}
	return (0);
}

int	take_dongles(t_coder *coder)
{
	pthread_mutex_lock(&coder->hub->heap_mutex);
	if (!coder->hub->heap)
		coder->hub->heap = coder;
	else
		coder->hub->params->scheduler(coder);
	pthread_mutex_unlock(&coder->hub->heap_mutex);
	if (coder->hub->params->scheduler == &edf && coder->id % 2 == 1)
	{
		pthread_mutex_lock(&coder->hub->count_mutex);
		coder->hub->uneven_start_count++;
		if (coder->hub->uneven_start_count
			== coder->hub->params->number_of_coders / 2)
			pthread_cond_broadcast(&coder->hub->start_signal);
		pthread_mutex_unlock(&coder->hub->count_mutex);
	}
	if (queue(coder) == 1)
		return (1);
	pthread_mutex_lock(&coder->hub->burnout_mutex);
	if (!coder->hub->burnout)
	{
		codexion_print(coder, "has taken a dongle");
		codexion_print(coder, "has taken a dongle");
	}
	pthread_mutex_unlock(&coder->hub->burnout_mutex);
	return (0);
}
