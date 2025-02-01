/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ray.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: trazanad <trazanad@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/10 08:31:05 by trazanad          #+#    #+#             */
/*   Updated: 2025/02/01 09:31:02 by trazanad         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

t_ray   ray_create(t_vec3 origin, t_vec3 direction)
{
    t_ray   ray;

    ray.origin = origin;
    ray.direction = direction;
    return (ray);
}

t_vec3  get_ray_direction(double coord[2], t_camera *camera)
{
    t_vec3  ray_direction;
    t_vec3  camera_right;
    t_vec3  camera_up;

    camera->orientation = vec3_normalize(camera->orientation);
    camera_right = vec3_normalize(vec3_cross_product(vec3_create(0, 1, 0), camera->orientation));
    camera_up = vec3_normalize(vec3_cross_product(camera->orientation, camera_right));
    ray_direction = vec3_add(
        vec3_add(
            vec3_scalar_mult(camera_right, -coord[0]),
            vec3_scalar_mult(camera_up, -coord[1])
        ),
        camera->orientation
    );
    return (vec3_normalize(ray_direction));
}

t_ray	visibility_ray(t_data* data, int coord[2])
{
	t_ray		ray;
	double		img_coord[2];
	t_camera*	camera;

	camera = data->camera;
	img_coord[0] = get_x_projected(coord[0], camera->field_view);
	img_coord[1] = get_y_projected(coord[1], camera->field_view);
	ray = ray_create(camera->position, get_ray_direction(img_coord, data->camera));
	return (ray);
}

t_vec3  ray_intersection_pt(t_ray ray, double distance)
{
    t_vec3  intersected_pt;

    intersected_pt = vec3_scalar_mult(ray.direction, distance);
    intersected_pt = vec3_add(ray.origin, intersected_pt);
    return (intersected_pt);
}

t_vec3  pt_to_lightvec(t_light  *light, t_ray ray, t_hit_pt *hit_pt)
{
    t_vec3  light_pos;
    t_shape *shape;
    t_vec3  intersected_pt;
    double   distance;

    shape = hit_pt->shape;
    distance = hit_pt->distance;
    light_pos = light->position;
    intersected_pt = ray_intersection_pt(ray, distance);
    return (vec3_normalize(vec3_substract(light_pos, intersected_pt)));
}
