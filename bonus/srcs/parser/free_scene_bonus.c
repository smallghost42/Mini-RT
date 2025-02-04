/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   free_scene_bonus.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: trazanad <trazanad@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/16 09:46:51 by ferafano          #+#    #+#             */
/*   Updated: 2025/02/04 10:29:01 by trazanad         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parser_bonus.h"

void	free_data_cone(t_data *data)
{
	t_cone	*tmp;
	t_cone	*tmp2;

	tmp = NULL;
	if (data->shape->cone)
		tmp = data->shape->cone->next;
	while (tmp != NULL)
	{
		tmp2 = tmp->next;
		free(tmp);
		tmp = tmp2;
	}
	if (data->shape->cone)
		free(data->shape->cone);
}

void	free_data_light(t_data *data)
{
	t_light	*tmp;
	t_light	*tmp2;

	tmp = NULL;
	if (data->light)
		tmp = data->light->next;
	while (tmp != NULL)
	{
		tmp2 = tmp->next;
		free(tmp);
		tmp = tmp2;
	}
	if (data->light)
		free(data->light);
}

void	free_data_sphere(t_data *data)
{
	t_sphere	*tmp;
	t_sphere	*tmp2;

	tmp = NULL;
	if (data->shape->sphere)
		tmp = data->shape->sphere->next;
	while (tmp != NULL)
	{
		tmp2 = tmp->next;
		free(tmp);
		tmp = tmp2;
	}
	if (data->shape->sphere)
		free(data->shape->sphere);
}

void	free_data_cylinder(t_data *data)
{
	t_cylinder	*tmp;
	t_cylinder	*tmp2;

	tmp = NULL;
	if (data->shape->cylinder)
		tmp = data->shape->cylinder->next;
	while (tmp != NULL)
	{
		tmp2 = tmp->next;
		free(tmp);
		tmp = tmp2;
	}
	if (data->shape->cylinder)
		free(data->shape->cylinder);
}

void	free_scene_data(t_data *data)
{
	if (data && data->ambient_lightning)
		free(data->ambient_lightning);
	if (data && data->camera)
		free(data->camera);
	if (data && data->light)
		free_data_light(data);
	if (data && data->shape->sphere)
		free_data_sphere(data);
	if (data && data->shape->plane)
		free_data_plane(data);
	if (data && data->shape->cylinder)
		free_data_cylinder(data);
	if (data && data->shape->cone)
		free_data_cone(data);
	if (data && data->shape)
		free(data->shape);
	if (data)
		free(data);
}
