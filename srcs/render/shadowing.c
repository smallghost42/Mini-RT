/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   shadowing.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: trazanad <trazanad@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/09 09:13:48 by trazanad          #+#    #+#             */
/*   Updated: 2025/02/03 14:10:23 by trazanad         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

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

int	obj_is_shadowed(t_data *data, t_ray ray, double distance, t_shape *s)
{
	double	d;
	int		shape_shadow[3];
	t_shape	*shape;

	shape = data->shape;
	shape_shadow[0] = plane_shadow(shape->plane, ray, distance, s);
	shape_shadow[1] = sphere_shadow(shape->sphere, ray, distance, s);
	shape_shadow[2] = cylinder_shadow(shape->cylinder, ray, distance, s);
	if (shape_shadow[0] || shape_shadow[1] || shape_shadow[2])
		return (1);
	return (0);
}

int	is_obj_shadowed(t_data *data, t_ray ray, t_hit_pt **hit_pt)
{
	int		is_shadowed;
	t_vec3	lightvec;
	t_ray	ray_2;
	t_light	*light;

	is_shadowed = 0;
	light = data->light;
	lightvec = vec3_substract(light->position, (*hit_pt)->pt);
	ray_2.origin = vec3_add((*hit_pt)->pt,
			vec3_scalar_mult((*hit_pt)->normal_vec, EPSILON));
	ray_2.direction = vec3_normalize(vec3_substract(light->position,
				(*hit_pt)->pt));
	if (obj_is_shadowed(data, ray_2, vec3_norm(lightvec), (*hit_pt)->shape))
		return (1);
	return (0);
}
