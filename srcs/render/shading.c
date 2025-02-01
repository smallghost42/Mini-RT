/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   shading.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: trazanad <trazanad@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/01 08:38:30 by trazanad          #+#    #+#             */
/*   Updated: 2025/02/01 08:41:41 by trazanad         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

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
        shade_coef = get_shiness(lightvec, hit_pt->normal_vec, ray);
    color = join_shade_color(data, hit_pt, shade_coef, bright_coef);
    color = color_scalar_mult(color, sh_coef);
    return (join_color(color));
}
