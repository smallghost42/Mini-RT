/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cone.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: trazanad <trazanad@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/27 12:48:15 by trazanad          #+#    #+#             */
/*   Updated: 2025/01/28 09:12:04 by trazanad         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

t_vec3  cone_normal_vec(t_ray ray, t_cone *cone, double distance, t_light *light)
{
    double   m;
    t_vec3  res[2];
    t_vec3  intersected_pt;
    t_vec3  vec[4];
    double  params[3];

    vec[0] = cone->vertex;
    vec[1] = cone->axis;
    vec[2] = vec3_substract(ray.origin, vec[0]);
    params[0] = tan(to_rad_angle(cone->angle));
    params[1] = cone->height;
    params[2] = 1 + params[0] * params[0];
    intersected_pt = ray_intersection_pt(ray, distance);
    m = vec3_dot_product(ray.direction, vec3_scalar_mult(vec[1], distance));
    m += vec3_dot_product(vec[2], vec[1]);
    res[0] = vec3_scalar_mult(vec[1], params[2] * m);
    res[0] = vec3_add(vec[0], res[0]);
    res[1] = vec3_normalize(vec3_substract(intersected_pt, res[0]));
    vec[3] = vec3_normalize(vec3_substract(light->position, intersected_pt));
    if (vec3_dot_product(vec[3], res[1]) < 0)
        res[1] = vec3_scalar_mult(res[1], -1);
    return (res[1]);
}

double   co_quadratic_solution(double params[5], t_vec3 vec[3], t_ray ray, double h)
{
    double   tmp;
    double   x[2];
    double   m[2];
    double   distance;

    distance = -1;
    tmp = vec3_dot_product(vec[2], vec[1]);
    x[0] = (-params[1] - params[4]) / (2.0 * params[0]);
    x[1] = (-params[1] + params[4]) / (2.0 * params[0]);
    m[0] = vec3_dot_product(ray.direction, vec3_scalar_mult(vec[1], x[0]));
    m[0] += tmp;
    m[1] = vec3_dot_product(ray.direction, vec3_scalar_mult(vec[1], x[1]));
    m[1] += tmp;
    if (x[0] > 0 && m[0] >= 0 &&  m[0] <= h)
        distance = x[0];
    if (x[1] > 0 && m[1] >= 0 &&  m[1] <= h)
    {
        if (distance < 0 || x[1] < distance)
            distance = x[1];
    }
    if (distance < 0)
        return (-1);
    return (distance);
}

double  cone_quadratic(t_vec3 vec[2], double params[2], t_ray ray)
{
    t_vec3  oc;
    t_vec3  q_params[3];
    double  distance;
    double  k;
    double  quadratic_params[5];

    oc = vec3_substract(ray.origin, vec[0]);
    k = 1 + params[0] * params[0];
    quadratic_params[0] = vec3_dot_product(ray.direction, ray.direction);
    quadratic_params[0] -= k * pow(vec3_dot_product(ray.direction, vec[1]), 2.0);
    quadratic_params[1] = - k * vec3_dot_product(ray.direction, vec[1]);
    quadratic_params[1] *= vec3_dot_product(oc, vec[1]) * 2;
    quadratic_params[1] += 2 * (vec3_dot_product(ray.direction, oc));
    quadratic_params[2] = vec3_dot_product(oc, oc);
    quadratic_params[2] -= k * pow(vec3_dot_product(oc, vec[1]), 2.0);
    quadratic_params[3] = quadratic_params[1] * quadratic_params[1];
    quadratic_params[3] -= 4.0 * quadratic_params[0] * quadratic_params[2];
    if (quadratic_params[3] < 0 || fabs(quadratic_params[0]) < 1e-6)
        return (-1);
    quadratic_params[4] = sqrt(quadratic_params[3]);
    q_params[0] = vec[0];
    q_params[1] = vec[1];
    q_params[2] = oc;
    distance = co_quadratic_solution(quadratic_params, q_params, ray, params[1]);
    return (distance);
}

double  cone_ray_hit_distance(t_ray ray, t_cone* cone)
{
    double  distance;
    t_vec3  cone_vec[2];
    double  cone_params[2];

    cone_vec[0] = cone->vertex;
    cone_vec[1] = cone->axis;
    cone_params[0] = tan(to_rad_angle(cone->angle));
    cone_params[1] = cone->height;
    if (cone_params[1] <= 0 || cone_params[1] <= 0)
        return (-1);
    distance = cone_quadratic(cone_vec, cone_params, ray);
    return (distance);
}
