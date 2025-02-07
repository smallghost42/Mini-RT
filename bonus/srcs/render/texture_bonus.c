/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   texture_bonus.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: trazanad <trazanad@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/06 15:23:12 by trazanad          #+#    #+#             */
/*   Updated: 2025/02/07 10:30:30 by trazanad         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt_bonus.h"

t_color	get_color_at(t_scene *scene, int x, int y)
{
	char	*data;
	t_color	color;
	int		c;
	int		pixel_pos;
	int		params[3];

	color = create_color(0, 0, 0);
	if (!scene->bump_image || x < 0 || y < 0)
		return (color);
	data = mlx_get_data_addr(scene->bump_image, &params[0], &params[1],
			&params[2]);
	x = x % scene->w_image;
	y = y % scene->h_image;
	pixel_pos = (y * params[1]) + (x * (params[0] / 8));
	c = *(int *)(data + pixel_pos);
	color.t = 1;
	color.r = (c >> 16) & 0XFF;
	color.g = (c >> 8) & 0XFF;
	color.b = c & 0XFF;
	return (color);
}

t_color	sp_texture_color(t_scene *scene, t_hit_pt *hit_pt)
{
	t_vec3		pt;
	t_color		color;
	t_sphere	*sphere;
	double		params[4];

	sphere = hit_pt->shape->sphere;
	color = create_color(0, 0, 0);
	if (!sphere)
		return (color);
	pt = vec3_substract(hit_pt->pt, sphere->center);
	params[0] = atan2(pt.x, pt.z);
	params[1] = acos(pt.y / sphere->radius);
	params[2] = params[0] / (2.0 * PI);
	params[2] = 1 - (params[2] + 0.5);
	params[3] = 1 - (params[1] / PI);
	params[2] = params[2] * scene->w_image;
	params[3] = params[3] * scene->h_image;
	color = get_color_at(scene, params[2], params[3]);
	return (color);
}
