/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   monitoring.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ayteyssi <ayteyssi@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/10 17:20:44 by ayteyssi          #+#    #+#             */
/*   Updated: 2026/12/14 19:15:41 by ayteyssi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"
#include <unistd.h>

/* to_add in millisec, result in usec */
static long long int	timeval_to_lli(struct timeval time, int to_add)
{
	long long int	result;

	result = time.tv_usec;
	result += time.tv_sec * 1000000LL;
	result += to_add * 1000LL;
	return (result);
}

static int	deadline_reached(t_coder *coder, t_params *params)
{
	struct timeval	time_now;

	gettimeofday(&time_now, NULL);
	if (timeval_to_lli(time_now, 0)
		> timeval_to_lli(coder->last_compile, params->time_to_burnout))
		return (1);
	return (0);
}

static void	monitor_start(t_coder *coder, int *i)
{
	*i = 0;
	gettimeofday(&coder->hub->program_start, NULL);
	pthread_mutex_lock(&coder->hub->burnout_mutex);
	coder->hub->burnout = 0;
	pthread_cond_broadcast(&coder->hub->start_signal);
	gettimeofday(&coder->hub->program_start, NULL);
	pthread_mutex_unlock(&coder->hub->burnout_mutex);
}

static int	compilation_finished(t_coder *coder)
{
	static int	count_finished = 0;
	int			local_finished;

	local_finished = coder->finished;
	pthread_mutex_unlock(&coder->mutex);
	if (local_finished == 1)
		count_finished++;
	else
		count_finished = 0;
	if (count_finished < coder->hub->params->number_of_coders)
		return (0);
	return (1);
}

void	*routine_monitor(void *data)
{
	t_coder	*coder;
	int		i;

	coder = data;
	monitor_start(coder, &i);
	while (1)
	{
		pthread_mutex_lock(&coder[i].mutex);
		if (coder[i].finished == 0
			&& deadline_reached(&coder[i], coder->hub->params))
		{
			pthread_mutex_lock(&coder[i].hub->burnout_mutex);
			coder[i].hub->burnout = 1;
			pthread_cond_broadcast(&coder[i].hub->burnout_signal);
			pthread_mutex_unlock(&coder[i].hub->burnout_mutex);
			coder[i].finished = 2;
			pthread_mutex_unlock(&coder[i].mutex);
			break ;
		}
		if (compilation_finished(&coder[i++]))
			break ;
		if (i == coder[i - 1].hub->params->number_of_coders)
			i = 0;
		usleep(1);
	}
	return (NULL);
}
