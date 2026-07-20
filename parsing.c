/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ayteyssi <ayteyssi@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/11 17:33:15 by ayteyssi          #+#    #+#             */
/*   Updated: 2026/07/20 10:35:35 by ayteyssi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"
#include <stdlib.h>
#include <string.h>

static void	*parse_scheduler(char *arg)
{
	if (strcmp("fifo", arg) == 0)
		return (&fifo);
	if (strcmp("edf", arg) == 0)
		return (&edf);
	return (NULL);
}

static int	is_int(char *str)
{
	int				i;
	long long int	value_check;

	i = 0;
	while (str[i])
	{
		if (i > 9 || (str[i] != '0' && str[i] != '1' && str[i] != '2'
				&& str[i] != '3' && str[i] != '4' && str[i] != '5'
				&& str[i] != '6' && str[i] != '7' && str[i] != '8'
				&& str[i] != '9'))
			return (0);
		i++;
	}
	value_check = atoi(str);
	if (value_check > 2147483647LL)
		return (0);
	return (1);
}

static int	parse_nbr(int *to_fill, char *arg, int zero_allowed)
{
	int	nb;

	if (!is_int(arg))
		return (-1);
	nb = atoi(arg);
	if (!zero_allowed)
	{
		if (nb < 1)
			return (-1);
	}
	else if (nb < 0)
		return (-1);
	*to_fill = nb;
	return (0);
}

char	*get_params(int ac, char **args, t_params *params)
{
	if (ac != 9)
		return ("There must be exactly 8 arguments\n");
	if (parse_nbr(&params->number_of_coders, args[0], 0))
		return ("number_of_coders must be an integer > 0\n");
	if (parse_nbr(&params->time_to_burnout, args[1], 1))
		return ("time_to_burnout must be a positive integer\n");
	if (parse_nbr(&params->time_to_compile, args[2], 1))
		return ("time_to_compile must be a positive integer\n");
	if (parse_nbr(&params->time_to_debug, args[3], 1))
		return ("time_to_debug must be a positive integer\n");
	if (parse_nbr(&params->time_to_refactor, args[4], 1))
		return ("time_to_refactor must be a positive integer\n");
	if (parse_nbr(&params->number_of_compiles_required, args[5], 0))
		return ("number_of_compiles_required must be an integer > 0\n");
	if (parse_nbr(&params->dongle_cooldown, args[6], 1))
		return ("dongle_cooldown must be a positive integer\n");
	params->scheduler = parse_scheduler(args[7]);
	if (!params->scheduler)
		return ("The scheduler needs to be exactly \"fifo\" or \"edf\"\n");
	return (NULL);
}
