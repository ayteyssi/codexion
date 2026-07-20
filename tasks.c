/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tasks.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ayteyssi <ayteyssi@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/25 14:45:31 by ayteyssi          #+#    #+#             */
/*   Updated: 2026/07/20 14:26:20 by ayteyssi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static int	compile(t_coder *coder, int compile_nb)
{
	if (take_dongles(coder) == 1)
		return (1);
	pthread_mutex_lock(&coder->hub->heap_mutex);
	pthread_mutex_lock(&coder->mutex);
	pthread_mutex_lock(&coder->hub->burnout_mutex);
	if (!coder->hub->burnout)
	{
		codexion_print(coder, "is compiling");
		out_queue(coder);
		pthread_mutex_unlock(&coder->hub->heap_mutex);
		if (compile_nb == coder->hub->params->number_of_compiles_required)
			coder->finished = 1;
		gettimeofday(&coder->last_compile, NULL);
		pthread_mutex_unlock(&coder->mutex);
	}
	if (wait(coder->hub, coder->hub->params->time_to_compile))
	{
		pthread_mutex_unlock(&coder->hub->heap_mutex);
		pthread_mutex_unlock(&coder->mutex);
		release_dongles(coder);
		return (1);
	}
	release_dongles(coder);
	return (0);
}

static int	debug(t_coder *coder)
{
	pthread_mutex_lock(&coder->hub->burnout_mutex);
	if (!coder->hub->burnout)
		codexion_print(coder, "is debugging");
	return (wait(coder->hub, coder->hub->params->time_to_debug));
}

static int	refactor(t_coder *coder)
{
	pthread_mutex_lock(&coder->hub->burnout_mutex);
	if (!coder->hub->burnout)
		codexion_print(coder, "is refactoring");
	return (wait(coder->hub, coder->hub->params->time_to_refactor));
}

static void	start_coder(t_coder *coder)
{
	pthread_mutex_lock(&coder->hub->burnout_mutex);
	while (coder->hub->burnout < 0)
		pthread_cond_wait(&coder->hub->start_signal,
			&coder->hub->burnout_mutex);
	pthread_mutex_unlock(&coder->hub->burnout_mutex);
	if (coder->hub->params->scheduler == &edf
		&& (coder->id % 2 == 0 || (coder->hub->params->number_of_coders % 2 == 1
				&& coder->id == coder->hub->params->number_of_coders)))
	{
		pthread_mutex_lock(&coder->hub->count_mutex);
		while (coder->hub->uneven_start_count
			< coder->hub->params->number_of_coders / 2)
			pthread_cond_wait(&coder->hub->start_signal,
				&coder->hub->count_mutex);
		pthread_mutex_unlock(&coder->hub->count_mutex);
	}
	pthread_mutex_lock(&coder->mutex);
	coder->last_compile = coder->hub->program_start;
	coder->finished = 0;
	pthread_mutex_unlock(&coder->mutex);
}

void	*coder_routine(void *data)
{
	int		i;
	t_coder	*coder;

	coder = data;
	start_coder(coder);
	i = 0;
	while (i < coder->hub->params->number_of_compiles_required)
	{
		if (compile(coder, i + 1) || debug(coder) || refactor(coder))
			break ;
		i++;
	}
	pthread_mutex_lock(&coder->mutex);
	if (coder->finished == 2)
	{
		pthread_mutex_lock(&coder->hub->burnout_mutex);
		codexion_print(coder, "burned out");
		pthread_mutex_unlock(&coder->hub->burnout_mutex);
	}
	pthread_mutex_unlock(&coder->mutex);
	return (NULL);
}
