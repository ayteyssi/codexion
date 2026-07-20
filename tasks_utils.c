/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tasks_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ayteyssi <ayteyssi@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/10 16:51:05 by ayteyssi          #+#    #+#             */
/*   Updated: 2026/07/20 13:49:09 by ayteyssi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"
#include <stdio.h>
#include <errno.h>

/* time_to_wait in milliseconds */
static void	absolute_waiting(int time_to_wait, struct timespec *abs_wait,
						struct timeval *optional_starting_point)
{
	struct timeval			starting_time;

	if (optional_starting_point)
		starting_time = *optional_starting_point;
	else
		gettimeofday(&starting_time, NULL);
	abs_wait->tv_sec = starting_time.tv_sec + time_to_wait / 1000;
	abs_wait->tv_nsec = (starting_time.tv_usec * 1000
			+ (time_to_wait % 1000) * 1000000);
	if (abs_wait->tv_nsec >= 1000000000)
	{
		abs_wait->tv_sec++;
		abs_wait->tv_nsec -= 1000000000;
	}
}

void	codexion_print(t_coder *coder, char *msg)
{
	struct timeval	time_now;
	long long int	timestamp;

	gettimeofday(&time_now, NULL);
	timestamp = (time_now.tv_sec - coder->hub->program_start.tv_sec) * 1000LL
		+ (time_now.tv_usec - coder->hub->program_start.tv_usec) / 1000LL;
	printf("%lli %i %s\n", timestamp, coder->id, msg);
}

int	wait(t_hub *hub, int time_to_wait)
{
	struct timespec	absolute_waiting_time;
	int				rc;

	if (time_to_wait < 1)
	{
		pthread_mutex_unlock(&hub->burnout_mutex);
		return (0);
	}
	absolute_waiting(time_to_wait, &absolute_waiting_time, NULL);
	while (!hub->burnout)
	{
		rc = pthread_cond_timedwait(&hub->burnout_signal, &hub->burnout_mutex,
				&absolute_waiting_time);
		if (rc == ETIMEDOUT)
			break ;
	}
	if (hub->burnout)
	{
		pthread_mutex_unlock(&hub->burnout_mutex);
		return (1);
	}
	pthread_mutex_unlock(&hub->burnout_mutex);
	return (0);
}
