/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   selecting.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: trazanad <trazanad@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/13 10:37:07 by trazanad          #+#    #+#             */
/*   Updated: 2025/01/28 15:00:07 by trazanad         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

void	select_other_shape(t_scene* scene, t_hit_pt **hit_pt)
{
	if ((*hit_pt)->shape->cylinder)
	{
		scene->selected_obj->cylinder = (*hit_pt)->shape->cylinder;
		scene->selected_obj->sphere = NULL;
		scene->selected_obj->cone = NULL;
		scene->selected_obj->plane = NULL;
		scene->select_camera = 0;
		scene->select_light = 0;
	}
	else if ((*hit_pt)->shape->cone)
	{
		scene->selected_obj->cone = (*hit_pt)->shape->cone;
		scene->selected_obj->sphere = NULL;
		scene->selected_obj->cylinder = NULL;
		scene->selected_obj->plane = NULL;
		scene->select_camera = 0;
		scene->select_light = 0;
	}
}

void	select_shape(t_scene* scene, t_hit_pt **hit_pt)
{
	if ((*hit_pt)->shape->sphere)
	{
		scene->selected_obj->sphere = (*hit_pt)->shape->sphere;
		scene->selected_obj->cylinder = NULL;
		scene->selected_obj->cone = NULL;
		scene->selected_obj->plane = NULL;
		scene->select_camera = 0;
		scene->select_light = 0;
	}
	else if ((*hit_pt)->shape->plane)
	{
		scene->selected_obj->plane = (*hit_pt)->shape->plane;
		scene->selected_obj->sphere = NULL;
		scene->selected_obj->cone = NULL;
		scene->selected_obj->cylinder = NULL;
		scene->select_camera = 0;
		scene->select_light = 0;
	}
	else
		select_other_shape(scene, hit_pt);
	scene->texture = 0;
}

void	select_object(int x, int y, t_scene *scene)
{
	int		coord[2];
	t_ray	ray;
	t_hit_pt	**hit_pt;

	coord[0] = x;
	coord[1] = y;
	ray = visibility_ray(scene->data, coord);
	hit_pt = &(scene->hit_pt);
	get_object_distance(scene->data, ray, &((*hit_pt)->shape));
	if (!(*hit_pt)->shape)
		return ;
	select_shape(scene, hit_pt);
}

