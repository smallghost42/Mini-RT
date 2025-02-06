/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   checkerboard_bonus.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: trazanad <trazanad@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/28 13:56:42 by trazanad          #+#    #+#             */
/*   Updated: 2025/02/06 15:35:31 by trazanad         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt_bonus.h"

int	uv_pattern_at(int width, int height, double u, double v)
{
	int	u2;
	int	v2;

	u2 = floor(u * width);
	v2 = floor(v * height);
	if ((u2 + v2) % 2 == 0)
		return (0);
	return (1);
}

int	sp_uv_pattern_at(int width, int height, t_vec3 pt, double radius)
{
	double	u;
	double	v;
	double	phi;
	double	theta;

	theta = atan2(pt.x, pt.z);
	phi = acos(pt.y / radius);
	u = theta / (2.0 * PI);
	u = 1 - (u + 0.5);
	v = 1 - (phi / PI);
	return (uv_pattern_at(width, height, u, v));
}

t_color	sp_pattern_color(int width, int height, t_hit_pt *hit_pt)
{
	t_vec3		pt;
	int			parity;
	t_color		color;
	t_sphere	*sphere;

	sphere = hit_pt->shape->sphere;
	color = create_color(0, 0, 0);
	if (!sphere)
		return (color);
	pt = vec3_substract(hit_pt->pt, sphere->center);
	parity = sp_uv_pattern_at(width, height, pt, sphere->radius);
	if (parity)
		color = create_color(255, 255, 255);
	return (color);
}

int	pl_uv_pattern_at(int width, int height, t_hit_pt *hit_pt, t_plane *plane)
{
	double	uv[2];
	double	scale;
	t_vec3	normal;
	t_vec3	params[4];

	scale = 0.5;
	params[0] = vec3_create(1, 0, 0);
	normal = hit_pt->normal_vec;
	if (fabs(normal.y) < 0.9)
		params[0] = vec3_create(0, 1, 0);
	params[1] = vec3_normalize(vec3_cross_product(params[0], normal));
	params[2] = vec3_normalize(vec3_cross_product(params[1], normal));
	params[3] = vec3_substract(hit_pt->pt, plane->center);
	uv[0] = vec3_dot_product(params[1], params[3]) * scale;
	uv[1] = vec3_dot_product(params[2], params[3]) * scale;
	return (uv_pattern_at(width, height, uv[0], uv[1]));
}

t_color	pattern_color(t_scene *scene, int width, int height, t_hit_pt *hit_pt)
{
	t_color	color;
	t_shape	*shape;

	shape = hit_pt->shape;
	color = create_color(0, 0, 0);
	if (!shape)
		return (color);
	if (shape->sphere)
	{
		if (scene->bump && scene->bump_image)
			color = sp_texture_color(scene, hit_pt);
		else
			color = sp_pattern_color(width, height, hit_pt);
	}
	else if (shape->plane)
		color = pl_pattern_color(width, height, hit_pt);
	else if (shape->cylinder)
		color = cy_pattern_color(width, height, hit_pt);
	else if (shape->cone)
		color = co_pattern_color(width, height, hit_pt);
	return (color);
}
