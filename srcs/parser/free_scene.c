/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   free_scene.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: trazanad <trazanad@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/16 09:46:51 by ferafano          #+#    #+#             */
/*   Updated: 2025/01/22 14:29:32 by trazanad         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parser.h"

void	free_data_plane(t_data *data)
{
	t_plane	*tmp;
	t_plane	*tmp2;

	tmp = NULL;
	if (data->shape->plane)
		tmp = data->shape->plane->next;
	while (tmp != NULL)
	{
		tmp2 = tmp->next;
		free(tmp);
		tmp = tmp2;
	}
	if (data->shape->plane)
		free(data->shape->plane);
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
	if (data->shape->plane)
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
	if (!data)
		return ;
	if (data && data->ambient_lightning)
		free(data->ambient_lightning);
	if (data && data->camera)
		free(data->camera);
	if (data && data->light)
		free(data->light);
	if (data && data->shape->sphere)
		free_data_sphere(data);
	if (data && data->shape->plane)
		free_data_plane(data);
	if (data && data->shape->cylinder)
		free_data_cylinder(data);
	if (data && data->shape)
		free(data->shape);
}
