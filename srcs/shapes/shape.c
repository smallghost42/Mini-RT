/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   shape.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: trazanad <trazanad@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/11 08:44:35 by trazanad          #+#    #+#             */
/*   Updated: 2025/01/29 16:11:51 by trazanad         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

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

double   get_diffuse_brightness(t_vec3 lightvec, t_vec3 normal_vec)
{
    double   coef;
    double   brightness;

    coef = 0.9;
    brightness = vec3_dot_product(normal_vec, lightvec);
    brightness = fmax(brightness, 0.1);
    return (brightness * coef);
}

double   get_shiness(t_vec3 lightvec, t_vec3 normal_vec, t_ray ray, int type)
{
    double   coef;
    double   shiness;
    double   shiness_coef;
    t_vec3  halfway_vec;

    coef = 0.5;
    shiness_coef = 128.0;
    halfway_vec = vec3_add(lightvec, vec3_scalar_mult(ray.direction, -1));
    halfway_vec = vec3_normalize(halfway_vec);
    shiness = vec3_dot_product(normal_vec, halfway_vec);
    shiness = fmax(shiness, 0.1);
    shiness = powf(shiness, shiness_coef);
    return (shiness * coef);
}

t_color get_hit_pt_color(t_hit_pt* hit_pt)
{
    t_color     color;
    t_shape *shape;

    shape = hit_pt->shape;
    color.t = 1;
    color.r = 0;
    color.g = 0;
    color.b = 0;
    if (!shape)
        return (color);
    if (shape->plane)
        color = shape->plane->color;
    else if (shape->sphere)
        color = shape->sphere->color;
    else if (shape->cylinder)
        color = shape->cylinder->color;
    else if (shape->cone)
        color = shape->cone->color;
    return (color);
}

t_color add_ambient_light(t_ambient_lightning *ambient_light, t_color obj_color)
{
    double   ratio;
    t_color color;
    t_color amb_color;

    amb_color = ambient_light->color;
    ratio = ambient_light->lightning_ratio;
    color.r = obj_color.r * amb_color.r * ratio / 255.0;
    color.g = obj_color.g * amb_color.g * ratio / 255.0;
    color.b = obj_color.b * amb_color.b * ratio / 255.0;
    return (color);
}

t_color add_diffuse_light(t_light* light, t_color obj_color, double brightness)
{
    double   ratio;
    t_color color;
    t_color light_color;

    light_color = light->color;
    ratio = light->brightness_ratio;
    // color.r = obj_color.r * light_color.r * ratio * brightness / 255.0;
    // color.g = obj_color.g * light_color.g * ratio * brightness / 255.0;
    // color.b = obj_color.b * light_color.b * ratio * brightness / 255.0;
    color.r = obj_color.r * ratio * brightness;
    color.g = obj_color.g * ratio * brightness;
    color.b = obj_color.b * ratio * brightness;
    return (color);
}

t_color add_specular_light(t_light* light, t_color obj_color, double shiness)
{
    double   ratio;
    t_color color;
    t_color light_color;

    light_color = light->color;
    ratio = light->brightness_ratio;
    // color.r = obj_color.r * light_color.r * ratio * shiness / 255.0;
    // color.g = obj_color.g * light_color.g * ratio * shiness / 255.0;
    // color.b = obj_color.b * light_color.b * ratio * shiness / 255.0;
    color.r = light_color.r * ratio * shiness ;
    color.g = light_color.g * ratio * shiness ;
    color.b = light_color.b * ratio * shiness ;
    return (color);
}

t_color join_shade_color(t_data *data, t_hit_pt *hit_pt, double shiness, double brightness)
{
    t_light  light;
    t_color  rcolor;
    t_color  new_color;
    t_color  color[3];

    rcolor = get_hit_pt_color(hit_pt);
    color[0] = add_ambient_light(data->ambient_lightning, rcolor);
    color[1] = add_diffuse_light(data->light, rcolor, brightness);
    color[2] = add_specular_light(data->light, rcolor, shiness);
    new_color.r = fmin(color[0].r + color[1].r + color[2].r, 255);
    new_color.g = fmin(color[0].g + color[1].g + color[2].g, 255);
    new_color.b = fmin(color[0].b + color[1].b + color[2].b, 255);
    return (new_color);
}

int get_shade_lighting(t_data *data, t_ray ray, t_hit_pt *hit_pt, double sh_coef)
{
    t_color color;
    t_vec3  lightvec;
    double   shade_coef;
    double   bright_coef;

    shade_coef = 0;
    lightvec = pt_to_lightvec(data->light, ray, hit_pt);
    bright_coef = get_diffuse_brightness(lightvec, hit_pt->normal_vec);
    if (sh_coef == 1)
        shade_coef = get_shiness(lightvec, hit_pt->normal_vec, ray, hit_pt->type);
    color = join_shade_color(data, hit_pt, shade_coef, bright_coef);
    color = color_scalar_mult(color, sh_coef);
    return (join_color(color));
}

t_color sum_color(t_color c, t_color d)
{
    t_color color;

    color.t = 1;
    color.r = fmin(c.r + d.r, 255);
    color.g = fmin(c.g + d.g, 255);
    color.b = fmin(c.b + d.b, 255);
    return (color);
}

void	update_pt_normal(t_hit_pt** hit_pt, double distance, t_ray ray, t_light *light)
{
	t_shape* shape;

	shape = (*hit_pt)->shape;
	if (shape->plane)
		(*hit_pt)->normal_vec = plane_normal_vec(shape->plane, light);
	else if (shape->sphere)
		(*hit_pt)->normal_vec = sphere_normal_vec(ray, distance, shape->sphere);
	else if (shape->cylinder)
		(*hit_pt)->normal_vec = cylinder_normal_vec(ray, shape->cylinder, distance, light);
	else if (shape->cone)
		(*hit_pt)->normal_vec = cone_normal_vec(ray, shape->cone, distance, light);
}

int get_multi_shade(t_scene *scene, t_ray ray, t_hit_pt **hit_pt, double sh_coef)
{
    t_color color[2];
    t_vec3  lightvec;
    t_light *light;
    double   shade_coef;
    double   bright_coef;

    light = scene->data->light;
    color[0] = create_color(0, 0, 0);
    shade_coef = 0;
    while (light)
    {
        update_pt_normal(hit_pt, (*hit_pt)->distance, ray, light);
        lightvec = pt_to_lightvec(light, ray, *hit_pt);
        bright_coef = get_diffuse_brightness(lightvec, (*hit_pt)->normal_vec);
        if (sh_coef == 1)
            shade_coef = get_shiness(lightvec, (*hit_pt)->normal_vec, ray, (*hit_pt)->type);
        color[1] = join_shade_color(scene->data, *hit_pt, shade_coef, bright_coef);
        color[1] = color_scalar_mult(color[1], sh_coef);
        color[0] = sum_color(color[0], color[1]);
        light = light->next;
    }
    return (join_color(color[0]));
}
