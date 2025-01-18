/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   distance.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: trazanad <trazanad@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/17 09:59:46 by trazanad          #+#    #+#             */
/*   Updated: 2025/01/17 10:00:45 by trazanad         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

   
float	get_sphere_distance(t_sphere* sphere, t_ray ray, t_shape** visible_object)
{
	float		distance;
	float		min_distance;
	float		radius;
	t_sphere*	sphere_next;
	t_vec3		center;

	min_distance = INFINITY;
	if (!sphere)
		return (INFINITY);
	distance = sphere_ray_hit_distance(ray, sphere->center, sphere->diameter / 2.0);
	if (distance >= 0 && distance < min_distance)
	{
		min_distance = distance;
		(*visible_object)->sphere = sphere;
	}
	sphere_next = sphere->next;
	while (sphere_next)
	{
		center = sphere_next->center;
		radius = sphere_next->diameter / 2.0;
		distance = sphere_ray_hit_distance(ray, center, radius);
		if (distance >= 0 && distance < min_distance)
		{
			min_distance = distance;
			(*visible_object)->sphere = sphere_next;
		}
		sphere_next = sphere_next->next;
	}
	return (min_distance);
}

float	get_plane_distance(t_plane* plane, t_ray ray, t_shape** visible_object)
{
	float		distance;
	float		min_distance;
	t_plane*	plane_next;
	t_vec3		orientation;
	t_vec3		center;

	min_distance = INFINITY;
	if (!plane)
		return (INFINITY);
	distance = plane_ray_hit_distance(ray, plane->center, plane->orientation);
	if (distance >= 0 && distance < min_distance)
	{
		min_distance = distance;
		(*visible_object)->plane = plane;
	}
	plane_next = plane->next;
	while (plane_next)
	{
		center = plane_next->center;
		orientation = plane_next->orientation;
		distance = plane_ray_hit_distance(ray, center, orientation);
		if (distance >= 0 && distance < min_distance)
		{
			min_distance = distance;
			(*visible_object)->plane = plane_next;
		}
		plane_next = plane_next->next;
	}
	return (min_distance);
}

float	get_cylinder_distance(t_cylinder* cylinder, t_ray ray, t_shape** visible_object)
{
	float		distance;
	float		min_distance;
	t_cylinder*	cylinder_next;
	float		diameter;
	float		height;
	t_vec3		orientation;
	t_vec3		center;

	min_distance = INFINITY;
	if (!cylinder)
		return (INFINITY);
	distance = cylinder_ray_hit_distance(ray, cylinder);
	if (distance >= 0 && distance < min_distance)
	{
		min_distance = distance;
		(*visible_object)->cylinder = cylinder;
	}
	cylinder_next = cylinder->next;
	while (cylinder_next)
	{
		center = cylinder_next->center;
		orientation = cylinder_next->orientation;
		diameter = cylinder_next->diameter;
		height = cylinder_next->height;
		distance = cylinder_ray_hit_distance(ray, cylinder_next);
		if (distance >= 0 && distance < min_distance)
		{
			min_distance = distance;
			(*visible_object)->cylinder = cylinder_next;
		}
		cylinder_next = cylinder_next->next;
	}
	return (min_distance);
}

float	get_object_distance(t_data* data, t_ray ray, t_shape** visible_object)
{
	t_shape*	shape;
	float		distance;
	float		obj_distance[3];

	distance = INFINITY;
	shape = data->shape;
	(*visible_object)->plane = NULL;
	(*visible_object)->sphere = NULL;
	(*visible_object)->cylinder = NULL;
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
