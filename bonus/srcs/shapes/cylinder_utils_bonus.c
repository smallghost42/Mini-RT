/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cylinder_utils_bonus.c                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: trazanad <trazanad@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/01 10:18:50 by trazanad          #+#    #+#             */
/*   Updated: 2025/02/04 10:30:37 by trazanad         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt_bonus.h"

double	cylinder_pt_height(t_ray ray, t_vec3 cylinder_vec[2], double distance)
{
	t_vec3	oc;
	t_vec3	tmp;
	double	m;

	oc = vec3_substract(ray.origin, cylinder_vec[0]);
	tmp = vec3_scalar_mult(cylinder_vec[1], distance);
	m = vec3_dot_product(ray.direction, tmp);
	m += vec3_dot_product(oc, cylinder_vec[1]);
	return (m);
}

t_vec3	format_cylinder_normal(t_cylinder *cylinder, t_light *light,
		t_vec3 normal, t_vec3 pt)
{
	t_vec3	base_pt;
	t_vec3	to_light;
	double	height;

	base_pt = vec3_substract(pt, cylinder->center);
	height = vec3_dot_product(base_pt, cylinder->orientation);
	height = fabs(height);
	if (fabs(height - cylinder->height * 0.5) < EPSILON)
		normal = cylinder->orientation;
	to_light = vec3_normalize(vec3_substract(light->position, pt));
	if (vec3_dot_product(to_light, normal) < 0)
		normal = vec3_scalar_mult(normal, -1);
	return (normal);
}

t_vec3	cylinder_normal_vec(t_ray ray, t_cylinder *cylinder, double distance,
		t_light *light)
{
	double	m;
	t_vec3	res[2];
	t_vec3	intersected_pt;
	t_vec3	cylinder_vec[2];
	double	cylinder_params[2];

	cylinder_vec[0] = cylinder->center;
	cylinder_vec[1] = cylinder->orientation;
	cylinder_params[0] = cylinder->radius;
	cylinder_params[1] = cylinder->height;
	intersected_pt = ray_intersection_pt(ray, distance);
	m = cylinder_pt_height(ray, cylinder_vec, distance);
	res[0] = vec3_add(cylinder_vec[0], vec3_scalar_mult(cylinder_vec[1], m));
	res[1] = vec3_normalize(vec3_substract(intersected_pt, res[0]));
	res[1] = format_cylinder_normal(cylinder, light, res[1], intersected_pt);
	return (res[1]);
}

double	get_cylinder_distance(t_cylinder *cylinder, t_ray ray,
		t_shape **visible_object)
{
	double	distance;
	double	min_distance;

	min_distance = INFINITY;
	if (!cylinder)
		return (INFINITY);
	distance = min_distance;
	while (cylinder)
	{
		distance = cylinder_ray_hit_distance(ray, cylinder);
		if (distance > EPSILON && distance + EPSILON < min_distance)
		{
			min_distance = distance;
			(*visible_object)->cylinder = cylinder;
		}
		cylinder = cylinder->next;
	}
	return (min_distance);
}
