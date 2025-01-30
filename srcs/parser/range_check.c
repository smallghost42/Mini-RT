/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   range_check.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: trazanad <trazanad@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/20 09:26:34 by ferafano          #+#    #+#             */
/*   Updated: 2025/01/27 12:51:34 by trazanad         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   range_check.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ferafano <ferafano@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/07 13:18:47 by ferafano          #+#    #+#             */
/*   Updated: 2025/01/20 13:23:35 by ferafano         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parser.h"

int valid_r_amb(char **str2, t_data *data)
{
	if (is_valid_double(str2[1], 1))
		return (1);
	data->ambient_lightning->lightning_ratio = ft_atof(str2[1]);
	if (data->ambient_lightning->lightning_ratio < 0.0 ||
		data->ambient_lightning->lightning_ratio > 1.0)
		return (1);
	if (check_valid_rgb(str2[2], &data->ambient_lightning->color))
		return (1);
	return (0);
}

int valid_r_cam(char **str2, t_data *data)
{
	if (check_valid_coordinate(str2[1], &data->camera->position))
		return (1);
	if (check_3dnormaliser(str2[2], &data->camera->orientation))
		return (1);
	if (ft_valid_int(str2[3]) || ft_atoi(str2[3]) < 0 || ft_atoi(str2[3]) > 180)
		return (1);
	data->camera->field_view = ft_atoi(str2[3]);
	return (0);
}

int valid_r_lig(char **str2, t_data *data)
{
	t_light *light;

	light = malloc(sizeof(t_light));
	if (!light)
		return (1);
	if (check_valid_coordinate(str2[1], &light->position))
		return (free(light), 1);
	if (is_valid_double(str2[2], 5))
		return (free(light), 1);
	light->brightness_ratio = ft_atof(str2[2]);
	if (light->brightness_ratio < 0.0 || light->brightness_ratio > 1.0)
		return (free(light), 1);
	if (check_valid_rgb(str2[3], &light->color))
		return (free(light), 1);
	light->shadowed = 0;
	light->next = NULL;
	if (data->light)
		add_back_light(&(data->light), light);
	else
		data->light = light;
	return (0);
}

int normalize_vector(t_vec3 *vec)
{
	double value;

	value = sqrt(vec->x * vec->x + vec->y * vec->y + vec->z * vec->z);
	if (value != 0)
	{
		vec->x = vec->x / value;
		vec->y = vec->y / value;
		vec->z = vec->z / value;
		return (0);
	}
	return (1);
}
