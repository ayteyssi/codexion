/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   monitoring.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ayteyssi <ayteyssi@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/10 17:20:44 by ayteyssi          #+#    #+#             */
/*   Updated: 2026/06/19 11:25:00 by ayteyssi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

int	deadline_reached(t_coder *coder, t_params *params)
{
	static int		sec_to_add;
	static int		usec_to_add;
	struct timeval	time_now;
	int				return_val;

	if (!coder)
	{
		sec_to_add = params->time_to_burnout / 1000;
		usec_to_add = (params->time_to_burnout % 1000) * 1000;
		return (0);
	}
	gettimeofday(&time_now, NULL);
	if (time_now.tv_sec > coder->last_compile.tv_sec + sec_to_add
		|| (time_now.tv_sec == coder->last_compile.tv_sec + sec_to_add
		&& time_now.tv_usec > coder->last_compile.tv_usec + usec_to_add))
		return_val = 1;
	else
		return_val = 0;
	return (return_val);
}

void	monitor_start(t_coder *coder)
{
	gettimeofday(&coder->hub->program_start, NULL);
	pthread_mutex_lock(&coder->hub->burnout_mutex);
	coder->hub->monitor_ready = 1;
	pthread_cond_broadcast(&coder->hub->signal);
	gettimeofday(&coder->hub->program_start, NULL);
	pthread_mutex_unlock(&coder->hub->burnout_mutex);
}

int	compilation_finished(t_coder *coder)
{
	static int	count_finished = 0;
	int			local_finished;

	local_finished = coder->finished;
	pthread_mutex_unlock(&coder->mutex);
	if (local_finished == 1)
		count_finished++;
	else
		count_finished = 0;
	if (count_finished == coder->hub->params->number_of_coders)
		return (1);
	return (0); 
}

void	*routine_monitor(void *data)
{
	t_coder	*coder;
	int		i;

	coder = data;
	i = 0;
	deadline_reached(NULL, coder[i].hub->params);
	monitor_start(coder);
	while (1)
	{
		pthread_mutex_lock(&coder[i].mutex);
		if (coder[i].finished == 0 && deadline_reached(&coder[i], NULL))
		{
			coder[i].finished = 2;
			pthread_mutex_lock(&coder[i].hub->burnout_mutex);
			coder[i].hub->burnout = 1;
			pthread_cond_broadcast(&coder[i].hub->signal);
			pthread_mutex_unlock(&coder[i].hub->burnout_mutex);
			pthread_mutex_unlock(&coder[i].mutex);
			break ;
		}
		if (compilation_finished(&coder[i++]))
			break ;
		if (i == coder[i - 1].hub->params->number_of_coders)
			i = 0;
	}
	return (NULL);
}
