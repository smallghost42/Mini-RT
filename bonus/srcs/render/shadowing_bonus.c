/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   shadowing_bonus.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: trazanad <trazanad@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/09 09:13:48 by trazanad          #+#    #+#             */
/*   Updated: 2025/02/04 10:30:27 by trazanad         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt_bonus.h"

int	sphere_shadow(t_sphere *spheres, t_ray ray, double distance, t_shape *shape)
{
	double		d;
	t_sphere	*sphere_next;

	if (shape->sphere)
	{
		d = sphere_ray_hit_distance(ray, shape->sphere->center,
				shape->sphere->radius);
		if (d > EPSILON && d + EPSILON < distance)
			return (0);
	}
	while (spheres)
	{
		if (shape->sphere != NULL && shape->sphere == spheres)
			spheres = spheres->next;
		if (spheres == NULL)
			break ;
		d = sphere_ray_hit_distance(ray, spheres->center, spheres->radius);
		if (d > EPSILON && d + EPSILON < distance)
			return (1);
		spheres = spheres->next;
	}
	return (0);
}

int	plane_shadow(t_plane *planes, t_ray ray, double distance, t_shape *shape)
{
	double	d;
	t_plane	*plane_next;

	if (shape->plane)
	{
		d = plane_ray_hit_distance(ray, shape->plane->center,
				shape->plane->orientation);
		if (d > EPSILON && d + EPSILON < distance)
			return (0);
	}
	while (planes)
	{
		if (shape->plane != NULL && shape->plane == planes)
			planes = planes->next;
		if (planes == NULL)
			break ;
		d = plane_ray_hit_distance(ray, planes->center, planes->orientation);
		if (d > EPSILON && d + EPSILON < distance)
			return (1);
		planes = planes->next;
	}
	return (0);
}

int	cylinder_shadow(t_cylinder *cylinders, t_ray ray, double distance,
		t_shape *shape)
{
	double		d;
	t_cylinder	*cylinder_next;

	if (shape->cylinder)
	{
		d = cylinder_ray_hit_distance(ray, shape->cylinder);
		if (d > EPSILON && d + EPSILON < distance)
			return (0);
	}
	while (cylinders)
	{
		if (shape->cylinder != NULL && shape->cylinder == cylinders)
			cylinders = cylinders->next;
		if (cylinders == NULL)
			break ;
		d = cylinder_ray_hit_distance(ray, cylinders);
		if (d > EPSILON && d + EPSILON < distance)
			return (1);
		cylinders = cylinders->next;
	}
	return (0);
}

int	cone_shadow(t_cone *cones, t_ray ray, double distance, t_shape *shape)
{
	double	d;
	t_cone	*cone_next;

	if (shape->cone)
	{
		d = cone_ray_hit_distance(ray, shape->cone);
		if (d > EPSILON && d + EPSILON < distance)
			return (0);
	}
	while (cones)
	{
		if (shape->cone != NULL && shape->cone == cones)
			cones = cones->next;
		if (cones == NULL)
			break ;
		d = cone_ray_hit_distance(ray, cones);
		if (d > EPSILON && d + EPSILON < distance)
			return (1);
		cones = cones->next;
	}
	return (0);
}

int	obj_is_shadowed(t_data *data, t_ray ray, double distance, t_shape *s)
{
	double	d;
	int		shape_shadow[4];
	t_shape	*shape;

	shape = data->shape;
	shape_shadow[0] = cone_shadow(shape->cone, ray, distance, s);
	shape_shadow[1] = sphere_shadow(shape->sphere, ray, distance, s);
	shape_shadow[2] = cylinder_shadow(shape->cylinder, ray, distance, s);
	shape_shadow[3] = plane_shadow(shape->plane, ray, distance, s);
	if (shape_shadow[0] || shape_shadow[1] || shape_shadow[2]
		|| shape_shadow[3])
		return (1);
	return (0);
}
