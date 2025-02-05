/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   shading.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: trazanad <trazanad@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/01 08:38:30 by trazanad          #+#    #+#             */
/*   Updated: 2025/02/05 15:29:57 by trazanad         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

t_color	add_ambient_light(t_ambient_lightning *ambient_light, t_color obj_color)
{
	double	ratio;
	t_color	color;
	t_color	amb_color;

	amb_color = ambient_light->color;
	ratio = ambient_light->lightning_ratio;
	color.t = 1;
	color.r = obj_color.r * amb_color.r * ratio / 255.0;
	color.g = obj_color.g * amb_color.g * ratio / 255.0;
	color.b = obj_color.b * amb_color.b * ratio / 255.0;
	return (color);
}

t_color	add_diffuse_light(t_light *light, t_color obj_color, double brightness)
{
	double	ratio;
	t_color	color;

	ratio = light->brightness_ratio;
	color.t = 1;
	color.r = obj_color.r * ratio * brightness;
	color.g = obj_color.g * ratio * brightness;
	color.b = obj_color.b * ratio * brightness;
	return (color);
}

t_color	join_shade_color(t_data *data, t_hit_pt *hit_pt, double shiness,
		double brightness)
{
	t_color	rcolor;
	t_color	new_color;
	t_color	color[2];

	rcolor = get_hit_pt_color(hit_pt);
	color[0] = add_ambient_light(data->ambient_lightning, rcolor);
	color[1] = add_diffuse_light(data->light, rcolor, brightness);
	new_color.t = 1;
	new_color.r = fmin(color[0].r + color[1].r, 255);
	new_color.g = fmin(color[0].g + color[1].g, 255);
	new_color.b = fmin(color[0].b + color[1].b, 255);
	return (new_color);
}

int	get_shade_lighting(t_data *data, t_ray ray, t_hit_pt *hit_pt,
		double sh_coef)
{
	t_color	color;
	t_vec3	lightvec;
	double	shade_coef;
	double	bright_coef;

	shade_coef = 0;
	lightvec = pt_to_lightvec(data->light, ray, hit_pt);
	bright_coef = get_diffuse_brightness(lightvec, hit_pt->normal_vec);
	color = join_shade_color(data, hit_pt, shade_coef, bright_coef);
	color = color_scalar_mult(color, sh_coef);
	return (join_color(color));
}
