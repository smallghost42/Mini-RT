/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   bump.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: trazanad <trazanad@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/06 10:01:24 by trazanad          #+#    #+#             */
/*   Updated: 2025/02/06 10:48:03 by trazanad         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt_bonus.h"

t_vec3  get_tan(t_vec3 pt)
{
    t_vec3  tan;

    tan = vec3_create(0, 0, 0);
    tan.x = 2.0 * PI * pt.z;
    tan.y = 0;
    tan.z = -2.0 * PI * pt.x;
    return (vec3_normalize(tan));
}

t_vec3  get_bitan(t_vec3 pt, double radius, double phi, double theta)
{
    t_vec3  bitan;

    bitan = vec3_create(0, 0, 0);
    bitan.x = PI * pt.y * cos(phi);
    bitan.y = -radius * PI * sin(theta);
    bitan.z = PI * pt.y * sin(phi);
    return (vec3_normalize(bitan));
}

t_color get_color_at(t_scene* scene, int x, int y)
{
    char*   data;
    t_color color;
    int     c;
    int     pixel_pos;
    int     params[3];

    color = create_color(0, 0, 0);
    if (!scene->bump_image || x < 0 || y < 0)
        return (color);
    data = mlx_get_data_addr(scene->bump_image, &params[0], &params[1], &params[2]);
    x = x % scene->w_image;
    y = y % scene->h_image;
    pixel_pos = (y * params[1]) + (x * (params[0] / 8));
    c = *(int *)(data + pixel_pos);
    color.r = (c >> 16) & 0XFF;
    color.g = (c >> 8) & 0XFF;
    color.b = c & 0XFF;
    return (color);
}

t_color sp_bump_color(t_scene* scene, t_hit_pt *hit_pt, int i, int j)
{
    t_vec3      pt;
    t_color     color;
    t_sphere    *sphere;
    double      params[4];

    color = create_color(0, 0, 0);
    sphere = hit_pt->shape->sphere;
    if (!sphere)
        return (color);
    pt = vec3_substract(hit_pt->pt, sphere->center);
    params[0] = atan2(pt.x, pt.z);
    params[1] = acos(pt.y / sphere->radius);
    params[2] = params[0] / (2.0 * PI);
    params[2] = 1 - (params[2] + 0.5);
    params[2] = params[2] * scene->w_image + i;
    params[3] = 1 - (params[1] / PI);
    params[3] = params[3] * scene->h_image + j;
    color = get_color_at(scene, params[2], params[3]);
    color = color_scalar_mult(color, 1.0f / 255.0f);
    return (color);
}

t_vec3  get_sp_bump_normal(t_sphere *sphere, t_vec3 normal, t_vec3 pt, double b_params[6])
{
    t_vec3  vec[4];
    t_vec3  bump_normal;
    
    vec[0] = get_tan(pt);
    vec[1] = get_bitan(pt, sphere->radius, b_params[1], b_params[0]);
    vec[2] = vec3_add(vec[0], vec3_scalar_mult(normal, b_params[3] - b_params[4]));
    vec[3] = vec3_add(vec[1], vec3_scalar_mult(normal, b_params[5] - b_params[4]));
    bump_normal = vec3_cross_product(vec[2], vec[3]);
    return (vec3_normalize(bump_normal));
}

t_vec3	sp_bump_normal_vec(t_scene* scene, t_ray ray, double distance)
{
    t_color     color;
    double      b_params[6];
    t_hit_pt*   hit_pt;
    t_vec3      normal[2];
    t_vec3      pt[2];

    hit_pt = scene->hit_pt;
	pt[0] = ray_intersection_pt(ray, distance);
    normal[0] = vec3_substract(pt[0], hit_pt->shape->sphere->center);
	normal[0] = vec3_normalize(normal[0]);
    if (scene->bump == 0)
        return (normal[0]);
    pt[1] = vec3_substract(pt[0], hit_pt->shape->sphere->center);
    b_params[0] = atan2(pt[1].x, pt[1].z);
    b_params[1] = acos(pt[1].y / hit_pt->shape->sphere->radius);
    b_params[2] = 0.4;
    color = sp_bump_color(scene, hit_pt, 1, 0);
    b_params[3] = (color.r + color.b + color.b) * b_params[2];
    color = sp_bump_color(scene, hit_pt, 0, 0);
    b_params[4] = (color.r + color.b + color.b) * b_params[2];
    color = sp_bump_color(scene, hit_pt, 0, 1);
    b_params[5] = (color.r + color.b + color.b) * b_params[2];
    normal[1] = get_sp_bump_normal(hit_pt->shape->sphere, normal[0], pt[0], b_params);
    return (normal[1]);
}
