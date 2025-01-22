/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   distance.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: trazanad <trazanad@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/17 09:59:46 by trazanad          #+#    #+#             */
/*   Updated: 2025/01/22 14:25:31 by trazanad         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

float	get_sphere_distance(t_sphere* sphere, t_ray ray, t_shape** visible_object)
{
	float		distance;
	float		min_distance;
	float		radius;
	t_vec3		center;

	min_distance = INFINITY;
	if (!sphere)
		return (INFINITY);
	distance = min_distance;
	while (sphere)
	{
		center = sphere->center;
		radius = sphere->radius;
		distance = sphere_ray_hit_distance(ray, center, radius);
		if (distance >= 0 && distance < min_distance)
		{
			min_distance = distance;
			(*visible_object)->sphere = sphere;
		}
		sphere = sphere->next;
	}
	return (min_distance);
}

float	get_plane_distance(t_plane* plane, t_ray ray, t_shape** visible_object)
{
	float		distance;
	float		min_distance;
	t_vec3		orientation;
	t_vec3		center;

	min_distance = INFINITY;
	if (!plane)
		return (INFINITY);
	distance = min_distance;
	while (plane)
	{
		center = plane->center;
		orientation = plane->orientation;
		distance = plane_ray_hit_distance(ray, center, orientation);
		if (distance >= 0 && distance < min_distance)
		{
			min_distance = distance;
			(*visible_object)->plane = plane;
		}
		plane = plane->next;
	}
	return (min_distance);
}

float	get_cylinder_distance(t_cylinder* cylinder, t_ray ray, t_shape** visible_object)
{
	float		distance;
	float		min_distance;

	min_distance = INFINITY;
	if (!cylinder)
		return (INFINITY);
	distance = min_distance;
	while (cylinder)
	{
		distance = cylinder_ray_hit_distance(ray, cylinder);
		if (distance >= 0 && distance < min_distance)
		{
			min_distance = distance;
			(*visible_object)->cylinder = cylinder;
		}
		cylinder = cylinder->next;
	}
	return (min_distance);
}

void	init_visible_obj(t_shape** visible_obj)
{
	(*visible_obj)->plane = NULL;
	(*visible_obj)->sphere = NULL;
	(*visible_obj)->cylinder = NULL;
}

float	get_object_distance(t_data* data, t_ray ray, t_shape** visible_object)
{
	t_shape*	shape;
	float		distance;
	float		obj_distance[3];

	distance = INFINITY;
	shape = data->shape;
	init_visible_obj(visible_object);
	obj_distance[0] = get_plane_distance(shape->plane, ray, visible_object);
	if (obj_distance[0] > 0 && obj_distance[0] < distance)
		distance = obj_distance[0];		
	obj_distance[1] = get_sphere_distance(shape->sphere, ray, visible_object);
	if (obj_distance[1] > 0 && obj_distance[1] < distance)
	{
		distance = obj_distance[1];
		(*visible_object)->plane = NULL;
	}
	obj_distance[2] = get_cylinder_distance(shape->cylinder, ray, visible_object);
	if (obj_distance[2] > 0 && obj_distance[2] < distance)
	{
		distance = obj_distance[2];
		(*visible_object)->plane = NULL;
		(*visible_object)->sphere = NULL;
	}
	return (distance);
}
