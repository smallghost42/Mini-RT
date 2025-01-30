/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   distance.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: trazanad <trazanad@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/17 09:59:46 by trazanad          #+#    #+#             */
/*   Updated: 2025/01/27 14:39:12 by trazanad         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

double	get_sphere_distance(t_sphere* sphere, t_ray ray, t_shape** visible_object)
{
	double		distance;
	double		min_distance;
	double		radius;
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
		if (distance >= 0 && distance + EPSILON < min_distance)
		{
			min_distance = distance;
			(*visible_object)->sphere = sphere;
		}
		sphere = sphere->next;
	}
	return (min_distance);
}

double	get_plane_distance(t_plane* plane, t_ray ray, t_shape** visible_object)
{
	double		distance;
	double		min_distance;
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
		if (distance >= 0 && distance + EPSILON < min_distance)
		{
			min_distance = distance;
			(*visible_object)->plane = plane;
		}
		plane = plane->next;
	}
	return (min_distance);
}

double	get_cylinder_distance(t_cylinder* cylinder, t_ray ray, t_shape** visible_object)
{
	double		distance;
	double		min_distance;

	min_distance = INFINITY;
	if (!cylinder)
		return (INFINITY);
	distance = min_distance;
	while (cylinder)
	{
		distance = cylinder_ray_hit_distance(ray, cylinder);
		if (distance >= 0 && distance + EPSILON < min_distance)
		{
			min_distance = distance;
			(*visible_object)->cylinder = cylinder;
		}
		cylinder = cylinder->next;
	}
	return (min_distance);
}

double	get_cone_distance(t_cone* cone, t_ray ray, t_shape** visible_object)
{
	double		distance;
	double		min_distance;

	min_distance = INFINITY;
	if (!cone)
		return (INFINITY);
	distance = min_distance;
	while (cone)
	{
		distance = cone_ray_hit_distance(ray, cone);
		if (distance >= 0 && distance + EPSILON < min_distance)
		{
			min_distance = distance;
			(*visible_object)->cone = cone;
		}
		cone = cone->next;
	}
	return (min_distance);
}

void	init_visible_obj(t_shape** visible_obj)
{
	(*visible_obj)->plane = NULL;
	(*visible_obj)->sphere = NULL;
	(*visible_obj)->cylinder = NULL;
	(*visible_obj)->cone = NULL;
}

double	poly_distance(t_shape* shape, t_ray ray, t_shape** visible_obj, double distance)
{
	double		obj_distance[2];

	obj_distance[0] = get_cylinder_distance(shape->cylinder, ray, visible_obj);
	if (obj_distance[0] > 0 && obj_distance[0] < distance)
	{
		distance = obj_distance[0];
		(*visible_obj)->plane = NULL;
		(*visible_obj)->sphere = NULL;
		(*visible_obj)->cone = NULL;
	}
	obj_distance[0] = get_cone_distance(shape->cone, ray, visible_obj);
	if (obj_distance[0] > 0 && obj_distance[0] < distance)
	{
		distance = obj_distance[0];
		(*visible_obj)->plane = NULL;
		(*visible_obj)->sphere = NULL;
		(*visible_obj)->cylinder = NULL;
	}
	return (distance);
}

double	get_object_distance(t_data* data, t_ray ray, t_shape** visible_object)
{
	t_shape*	shape;
	double		distance;
	double		obj_distance[3];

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
		(*visible_object)->cone = NULL;
	}
	distance = poly_distance(shape, ray, visible_object, distance);
	return (distance);
}
