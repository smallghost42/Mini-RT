/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cylinder.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: trazanad <trazanad@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/11 15:42:11 by trazanad          #+#    #+#             */
/*   Updated: 2025/01/25 06:17:53 by trazanad         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

double cy_disk_distance(t_ray ray, t_vec3 axis, t_vec3 center, double height, double radius)
{
    t_vec3  c[2];
    t_vec3  pt[2];
    double  t[3];
    double distance;

    c[0] = vec3_add(center, vec3_scalar_mult(axis, height * 0.5));
    c[1] = vec3_substract(center, vec3_scalar_mult(axis, height * 0.5));
    t[3] = vec3_dot_product(axis, ray.direction);
    if (fabs(t[3]) < 1e-6)
        return (-1);
    t[0] = vec3_dot_product(axis, vec3_substract(c[0], ray.origin)) / t[3];
    t[1] = vec3_dot_product(axis, vec3_substract(c[1], ray.origin)) / t[3];
    pt[0] = ray_intersection_pt(ray, t[0]);
    pt[1] = ray_intersection_pt(ray, t[1]);
    if (vec3_norm(vec3_substract(pt[0], c[0])) > radius)
        t[0] = -1;
    if (vec3_norm(vec3_substract(pt[1], c[1])) > radius)
        t[1] = -1;
    distance = -1;
    if (t[0] > 0)
        distance = t[0];
    if (t[1] > 0 && (distance < 0 || t[1] < t[0]))
        distance = t[1];
    return (distance);
}

double   quadratic_solution(double params[5], t_vec3 vec[3], t_ray ray, double h)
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
    if (x[0] > 0 && m[0] >= -h * 0.5 &&  m[0] <= h * 0.5)
        distance = x[0];
    if (x[1] > 0 && m[1] >= -h * 0.5 &&  m[1] <= h * 0.5 && (distance < 0 || x[1] < distance))
        distance = x[1];
    if (distance < 0)
        return (-1);
    return (distance);
}

double   cylinder_quadratic(t_vec3 vec[2], double  params[2], t_ray ray)
{
    t_vec3  oc;
    t_vec3  q_params[3];
    double   distance;
    double   quadratic_params[5];

    oc = vec3_substract(ray.origin, vec[0]);
    quadratic_params[0] = vec3_dot_product(ray.direction, ray.direction);
    quadratic_params[0] -= powf(vec3_dot_product(ray.direction, vec[1]), 2.0);
    quadratic_params[1] = vec3_dot_product(ray.direction, vec[1]);
    quadratic_params[1] *= vec3_dot_product(oc, vec[1]);
    quadratic_params[1] -= vec3_dot_product(ray.direction, oc);
    quadratic_params[1] *= -2;
    quadratic_params[2] = vec3_dot_product(oc, oc) - (params[0] * params[0]);
    quadratic_params[2] -= powf(vec3_dot_product(oc, vec[1]), 2.0);
    quadratic_params[3] = quadratic_params[1] * quadratic_params[1];
    quadratic_params[3] -= 4.0 * quadratic_params[0] * quadratic_params[2];
    if (quadratic_params[3] < 0 || fabs(quadratic_params[0]) < 1e-6)
        return (-1);
    quadratic_params[4] = sqrt(quadratic_params[3]);
    q_params[0] = vec[0];
    q_params[1] = vec[1];
    q_params[2] = oc;
    distance = quadratic_solution(quadratic_params, q_params, ray, params[1]);
    return (distance);
}

double   cylinder_ray_hit_distance(t_ray ray, t_cylinder* cylinder)
{
    double   cy_distane;
    double   disk_distane;
    t_vec3  cylinder_vec[2];
    double   cylinder_params[2];

    cylinder_vec[0] = cylinder->center;
    cylinder_vec[1] = cylinder->orientation;
    cylinder_params[0] = cylinder->radius;
    cylinder_params[1] = cylinder->height;
    if (cylinder->radius <= 0 || cylinder->height <= 0)
        return (-1);
    cy_distane = cylinder_quadratic(cylinder_vec, cylinder_params, ray);
    disk_distane = cy_disk_distance(ray, cylinder->orientation,cylinder->center, cylinder->height, cylinder->radius);
    if (cy_distane < 0)
        return (disk_distane);
    if (disk_distane < 0)
        return (cy_distane);
    cy_distane = fmin(cy_distane, disk_distane);
    return (fmin(cy_distane, disk_distane));
}

double   cylinder_pt_height(t_ray ray, t_vec3 cylinder_vec[2], double distance)
{
    t_vec3  oc;
    t_vec3 tmp;
    double   m;

    oc = vec3_substract(ray.origin, cylinder_vec[0]);
    tmp = vec3_scalar_mult(cylinder_vec[1], distance);
    m = vec3_dot_product(ray.direction, tmp);
    m += vec3_dot_product(oc, cylinder_vec[1]);
    return (m);
}

t_vec3  format_cylinder_normal(t_cylinder *cylinder, t_light *light, t_vec3 normal, t_vec3 pt)
{
    t_vec3  base_pt;
    t_vec3  to_light;
    double  height;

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

t_vec3  cylinder_normal_vec(t_ray ray, t_cylinder* cylinder, double distance, t_light *light)
{
    double   m;
    t_vec3  res[2];
    t_vec3  intersected_pt;
    t_vec3  cylinder_vec[2];
    double   cylinder_params[2];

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
