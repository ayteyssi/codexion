/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tasks.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ayteyssi <ayteyssi@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/25 14:45:31 by ayteyssi          #+#    #+#             */
/*   Updated: 2026/07/12 02:50:19 by ayteyssi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

int	compile(t_coder *coder, int compile_nb)
{
	if (take_dongles(coder) == 1)
		return (1);
	pthread_mutex_lock(&coder->hub->burnout_mutex);
	if (!coder->hub->burnout)
	{
		pthread_mutex_lock(&coder->mutex);
		codexion_print(coder, "is compiling");
		if (compile_nb == coder->hub->params->number_of_compiles_required)
			coder->finished = 1;
		pthread_mutex_unlock(&coder->mutex);
	}
	if (wait(coder->hub, coder->hub->params->time_to_compile))
	{
		release_dongles(coder);
		return (1);
	}
	release_dongles(coder);
	return (0);
}

int	debug(t_coder *coder)
{
	pthread_mutex_lock(&coder->hub->burnout_mutex);
	if (!coder->hub->burnout)
		codexion_print(coder, "is debugging");
	return (wait(coder->hub, coder->hub->params->time_to_debug));
}

int	refactor(t_coder *coder)
{
	pthread_mutex_lock(&coder->hub->burnout_mutex);
	if (!coder->hub->burnout)
		codexion_print(coder, "is refactoring");
	return (wait(coder->hub, coder->hub->params->time_to_refactor));
}

void	*routine(void *data)
{
	int		i;
	t_coder	*coder;

	coder = data;
	pthread_mutex_lock(&coder->hub->burnout_mutex);
	while (coder->hub->monitor_ready != 1)
		pthread_cond_wait(&coder->hub->signal, &coder->hub->burnout_mutex);
	pthread_mutex_unlock(&coder->hub->burnout_mutex);
	pthread_mutex_lock(&coder->mutex);
	coder->last_compile = coder->hub->program_start;
	coder->finished = 0;
	pthread_mutex_unlock(&coder->mutex);
	i = 0;
	while (i < coder->hub->params->number_of_compiles_required) // faire continuer indéfiniment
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
