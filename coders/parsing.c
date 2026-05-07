/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ayteyssi <ayteyssi@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/28 16:04:39 by ayteyssi          #+#    #+#             */
/*   Updated: 2026/05/07 18:02:23 by ayteyssi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"
#include <stdlib.h>

t_params	parse_args(char **args)
{
	t_params	params;

	params.number_of_coders = atoi(args[0]);
	params.time_to_burnout = atoi(args[1]) * 1000;
	params.time_to_compile = atoi(args[2]) * 1000;
	params.time_to_debug = atoi(args[3]) * 1000;
	params.time_to_refactor = atoi(args[4]) * 1000;
	params.number_of_compiles_required = atoi(args[5]);
	params.dongle_cooldown = atoi(args[6]) * 1000; /*pas fini*/
	return (params);
}
