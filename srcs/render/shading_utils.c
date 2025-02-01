/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   shading_utils.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: trazanad <trazanad@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/11 08:44:35 by trazanad          #+#    #+#             */
/*   Updated: 2025/02/01 09:30:15 by trazanad         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

double   get_diffuse_brightness(t_vec3 lightvec, t_vec3 normal_vec)
{
    double   coef;
    double   brightness;

    coef = 1.0;
    brightness = vec3_dot_product(normal_vec, lightvec);
    brightness = fmax(brightness, 0.1);
    return (brightness * coef);
}

double   get_shiness(t_vec3 lightvec, t_vec3 normal_vec, t_ray ray)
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
    return (color);
}
