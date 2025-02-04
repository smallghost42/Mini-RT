/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   shading_bonus.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: trazanad <trazanad@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/11 08:44:35 by trazanad          #+#    #+#             */
/*   Updated: 2025/02/04 10:30:17 by trazanad         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt_bonus.h"

t_color	get_ambient_color(t_data *data, t_hit_pt *hit_pt)
{
	t_color				color;
	t_ambient_lightning	*ambient_light;
	t_color				surface_color;

	ambient_light = data->ambient_lightning;
	surface_color = get_default_color(hit_pt->shape);
	return (add_ambient_light(ambient_light, surface_color));
}

t_color	join_shade_color(t_data *data, t_hit_pt *hit_pt, double shiness,
		double brightness)
{
	t_light	light;
	t_color	rcolor;
	t_color	new_color;
	t_color	color[2];

	rcolor = get_default_color(hit_pt->shape);
	color[0] = add_diffuse_light(data->light, rcolor, brightness);
	color[1] = add_specular_light(data->light, rcolor, shiness);
	new_color.r = fmin(color[0].r + color[1].r, 255);
	new_color.g = fmin(color[0].g + color[1].g, 255);
	new_color.b = fmin(color[0].b + color[1].b, 255);
	return (new_color);
}

int	get_shadowed(t_data *data, t_hit_pt *hit_pt, t_vec3 to_light)
{
	t_ray	ray_2;
	t_vec3	pos;
	int		pt_light;
	int		is_shadowed;

	pos = vec3_scalar_mult(hit_pt->normal_vec, EPSILON);
	ray_2.origin = vec3_add(hit_pt->pt, pos);
	ray_2.direction = vec3_normalize(to_light);
	pt_light = vec3_norm(to_light);
	is_shadowed = obj_is_shadowed(data, ray_2, pt_light, hit_pt->shape);
	return (is_shadowed);
}

t_color	get_point_color(t_data *data, t_ray ray, t_light *light,
		t_hit_pt *hit_pt)
{
	t_vec3	l_vec;
	t_vec3	to_light;
	t_color	color[2];
	double	coef[2];
	int		is_shadowed;

	color[0] = create_color(0, 0, 0);
	to_light = vec3_substract(light->position, hit_pt->pt);
	is_shadowed = get_shadowed(data, hit_pt, to_light);
	l_vec = vec3_normalize(to_light);
	coef[0] = get_diffuse_brightness(l_vec, hit_pt->normal_vec);
	coef[1] = 0;
	if (!is_shadowed)
		coef[1] = get_shiness(l_vec, hit_pt->normal_vec, ray);
	color[1] = join_shade_color(data, hit_pt, coef[1], coef[0]);
	if (is_shadowed)
		color[1] = color_scalar_mult(color[1], SHADOW_COEF);
	color[0] = sum_color(color[0], color[1]);
	return (color[0]);
}

int	get_object_color(t_data *data, t_ray ray, t_hit_pt **hit_pt)
{
	t_color	color[2];
	t_light	*light;

	light = data->light;
	color[0] = get_ambient_color(data, *hit_pt);
	while (light)
	{
		update_hit_pt(hit_pt, (*hit_pt)->distance, ray, light);
		color[1] = get_point_color(data, ray, light, *hit_pt);
		color[0] = sum_color(color[0], color[1]);
		light = light->next;
	}
	return (join_color(color[0]));
}
