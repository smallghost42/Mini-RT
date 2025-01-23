/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   plane.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: trazanad <trazanad@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/11 14:22:35 by trazanad          #+#    #+#             */
/*   Updated: 2025/01/23 15:22:08 by trazanad         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

double	plane_ray_hit_distance(t_ray ray, t_vec3 plane_pt, t_vec3 plane_normal)
{
	double	distance;
	double	denom;
	t_vec3	camera_to_point;

	camera_to_point = vec3_substract(plane_pt, ray.origin);
	distance = vec3_dot_product(plane_normal, camera_to_point);
	denom = vec3_dot_product(plane_normal, ray.direction);
	if (fabs(denom) < 1e-6)
		return (-1);
    distance /= denom;
	return (distance);
}

t_vec3	plane_normal_vec(t_plane* plane, t_light *light)
{
	t_vec3	light_pos;
	t_vec3	normal_vec;
	t_vec3	to_light_vec;

	light_pos = light->position;
	normal_vec = plane->orientation;
	to_light_vec = vec3_substract(light_pos, plane->center);
	to_light_vec = vec3_get_normalize(to_light_vec);
	if (vec3_dot_product(normal_vec, to_light_vec) < 0)
		normal_vec = vec3_scalar_mult(normal_vec, -1);
	return (normal_vec);
}
