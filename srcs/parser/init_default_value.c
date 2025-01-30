/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_default_value.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ferafano <ferafano@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/20 09:26:34 by ferafano          #+#    #+#             */
/*   Updated: 2025/01/22 11:43:07 by ferafano         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_default_value.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ferafano <ferafano@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/15 09:33:39 by ferafano          #+#    #+#             */
/*   Updated: 2025/01/16 09:48:54 by ferafano         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parser.h"

void	create_default_a_c_l(t_data *data)
{
	data->ambient_lightning->lightning_ratio = 0.2;
	data->camera->position.x = 50.0;
	data->camera->position.y = 50.0;
	data->camera->position.z = 1.0;
	data->camera->field_view = 180;
	data->camera->orientation.x = 0.0;
	data->camera->orientation.y = 0.0;
	data->camera->orientation.z = 0.0;
}

void	init_shape(t_shape *shape)
{
	shape->sphere = NULL;
	shape->plane = NULL;
	shape->cylinder = NULL;
	shape->cone = NULL;
}

int	alloc_data_default(t_data *data)
{
	data->ambient_lightning = malloc(sizeof(t_ambient_lightning));
	data->camera = malloc(sizeof(t_camera));
	data->shape = malloc(sizeof(t_shape));
	if (!data->ambient_lightning || !data->camera || !data->shape)
		return (1);
	create_default_a_c_l(data);
	init_shape(data->shape);
	data->light = NULL;
	return (0);
}
