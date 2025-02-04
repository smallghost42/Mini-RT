/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   shading_utils.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: trazanad <trazanad@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/11 08:44:35 by trazanad          #+#    #+#             */
/*   Updated: 2025/02/04 12:49:22 by trazanad         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

double	get_diffuse_brightness(t_vec3 lightvec, t_vec3 normal_vec)
{
	double	coef;
	double	brightness;

	coef = 1.0;
	brightness = vec3_dot_product(normal_vec, lightvec);
	brightness = fmax(brightness, 0.1);
	return (brightness * coef);
}

t_color	get_hit_pt_color(t_hit_pt *hit_pt)
{
	t_color	color;
	t_shape	*shape;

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
