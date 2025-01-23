/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ray.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: trazanad <trazanad@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/10 08:31:05 by trazanad          #+#    #+#             */
/*   Updated: 2025/01/23 15:22:08 by trazanad         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ray.h"
#include "minirt.h"

t_ray   *ray_allocate(t_vec3 origin, t_vec3 direction)
{
    t_ray   *ray;

    ray = malloc(sizeof(t_ray));
    if (!ray)
        return (NULL);
    ray->origin = origin;
    ray->direction = direction;
    return (ray);
}

t_ray   ray_create(t_vec3 origin, t_vec3 direction)
{
    t_ray   ray;

    ray.origin = origin;
    ray.direction = direction;
    return (ray);
}

t_vec3  get_intersection(t_ray ray, double ray_param)
{
    t_vec3  vector;
    t_vec3  tmp;

    tmp = vec3_scalar_mult(ray.direction, ray_param);
    vector = vec3_add(ray.origin, tmp);
    return (vector);
}

t_vec3  get_ray_direction(double coord[2], t_camera *camera)
{
    t_vec3  ray_direction;
    t_vec3  camera_right;
    t_vec3  camera_up;

    camera->orientation = vec3_get_normalize(camera->orientation);
    camera_right = vec3_get_normalize(vec3_cross_product(vec3_create(0, 1, 0), camera->orientation));
    camera_up = vec3_get_normalize(vec3_cross_product(camera->orientation, camera_right));
    ray_direction = vec3_add(
        vec3_add(
            vec3_scalar_mult(camera_right, -coord[0]),
            vec3_scalar_mult(camera_up, -coord[1])
        ),
        camera->orientation
    );
    return (vec3_get_normalize(ray_direction));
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
