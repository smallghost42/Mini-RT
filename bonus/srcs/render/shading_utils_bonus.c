/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   shading_utils_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: trazanad <trazanad@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/01 10:31:35 by trazanad          #+#    #+#             */
/*   Updated: 2025/02/04 10:30:08 by trazanad         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt_bonus.h"

double	get_diffuse_brightness(t_vec3 lightvec, t_vec3 normal_vec)
{
	double	coef;
	double	brightness;

	coef = 0.9;
	brightness = vec3_dot_product(normal_vec, lightvec);
	brightness = fmax(brightness, 0.1);
	return (brightness * coef);
}

double	get_shiness(t_vec3 lightvec, t_vec3 normal_vec, t_ray ray)
{
	double	coef;
	double	shiness;
	double	shiness_coef;
	t_vec3	halfway_vec;

	coef = 0.5;
	shiness_coef = 128.0;
	halfway_vec = vec3_add(lightvec, vec3_scalar_mult(ray.direction, -1));
	halfway_vec = vec3_normalize(halfway_vec);
	shiness = vec3_dot_product(normal_vec, halfway_vec);
	shiness = fmax(shiness, 0.1);
	shiness = powf(shiness, shiness_coef);
	return (shiness * coef);
}

t_color	add_ambient_light(t_ambient_lightning *ambient_light, t_color obj_color)
{
	double	ratio;
	t_color	color;
	t_color	amb_color;

	amb_color = ambient_light->color;
	ratio = ambient_light->lightning_ratio;
	color.r = obj_color.r * amb_color.r * ratio / 255.0;
	color.g = obj_color.g * amb_color.g * ratio / 255.0;
	color.b = obj_color.b * amb_color.b * ratio / 255.0;
	return (color);
}

t_color	add_diffuse_light(t_light *light, t_color obj_color, double brightness)
{
	double	ratio;
	t_color	color;
	// t_color	light_color;

	// light_color = light->color;
	ratio = light->brightness_ratio;
	// color.r = obj_color.r * light_color.r * ratio * brightness / 255.0;
	// color.g = obj_color.g * light_color.g * ratio * brightness / 255.0;
	// color.b = obj_color.b * light_color.b * ratio * brightness / 255.0;
	color.r = obj_color.r * ratio * brightness;
	color.g = obj_color.g * ratio * brightness;
	color.b = obj_color.b * ratio * brightness;
	return (color);
}

t_color	add_specular_light(t_light *light, t_color obj_color, double shiness)
{
	double	ratio;
	t_color	color;
	t_color	light_color;

	light_color = light->color;
	ratio = light->brightness_ratio;
	// color.r = obj_color.r * light_color.r * ratio * shiness / 255.0;
	// color.g = obj_color.g * light_color.g * ratio * shiness / 255.0;
	// color.b = obj_color.b * light_color.b * ratio * shiness / 255.0;
	color.r = light_color.r * ratio * shiness;
	color.g = light_color.g * ratio * shiness;
	color.b = light_color.b * ratio * shiness;
	return (color);
}
