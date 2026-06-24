/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ayteyssi <ayteyssi@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/11 17:33:15 by ayteyssi          #+#    #+#             */
/*   Updated: 2026/06/19 10:27:55 by ayteyssi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"
#include <stdlib.h>

void	get_params(char **args, t_params *params)
{
	params->number_of_coders = atoi(args[0]);
	params->time_to_burnout = atoi(args[1]);
	params->time_to_compile = atoi(args[2]);
	params->time_to_debug = atoi(args[3]);
	params->time_to_refactor = atoi(args[4]);
	params->number_of_compiles_required = atoi(args[5]);
	params->dongle_cooldown = atoi(args[6]); /*pas fini*/
	//params->scheduler = &fifo;
}
