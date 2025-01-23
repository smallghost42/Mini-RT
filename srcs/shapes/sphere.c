/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sphere.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: trazanad <trazanad@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/11 08:56:33 by trazanad          #+#    #+#             */
/*   Updated: 2025/01/23 15:22:08 by trazanad         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

double   sphere_ray_hit_distance(t_ray ray, t_vec3 center, double radius)
{
    t_vec3  oc;
    double   x[2];
    double   distance;
    double   quadratic_params[5];

    oc = vec3_substract(ray.origin, center);
    quadratic_params[0] = vec3_dot_product(ray.direction, ray.direction);
    quadratic_params[1] = 2.0 * vec3_dot_product(oc, ray.direction);
    quadratic_params[2] = vec3_dot_product(oc, oc) - (radius * radius);
    quadratic_params[3] = quadratic_params[1] * quadratic_params[1];
    quadratic_params[3] -=  (4.0 * quadratic_params[0] * quadratic_params[2]);
    if (quadratic_params[3] < 0 || fabs(quadratic_params[0]) < 1e-6)
        return (-1);
    if (quadratic_params[3] == 0)
        return (-quadratic_params[1] / (2.0 * quadratic_params[0]));
    quadratic_params[4] = sqrt(quadratic_params[3]);
    x[0] = -quadratic_params[1] - quadratic_params[4];
    distance = -1;
    if (x[0] > 0)
        distance = x[0];
    x[1] = -quadratic_params[1] + quadratic_params[4];
    if (x[1] > 0 && x[1] < distance)
        distance = x[1];
    return (distance / (2.0 * quadratic_params[0]));
}

t_vec3  sphere_normal_vec(t_ray ray, double distance, t_sphere* sphere)
{
    t_vec3  intersected_pt;

    intersected_pt = ray_intersection_pt(ray, distance);
    return (vec3_get_normalize(vec3_substract(intersected_pt, sphere->center)));
}
