/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   checkerboard.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: trazanad <trazanad@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/28 13:56:42 by trazanad          #+#    #+#             */
/*   Updated: 2025/01/29 10:42:11 by trazanad         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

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

t_color create_color(int r, int g, int b)
{
    t_color color;

    color.r = r;
    color.g = g;
    color.b = b;
    return (color);
}

t_color sp_pattern_color(int width, int height, t_hit_pt *hit_pt)
{
	t_vec3		pt;
    int         parity;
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

int	pl_uv_pattern_at(int width, int height, t_hit_pt *hit_pt, t_plane* plane)
{
	double	uv[2];
	double	scale;
	t_vec3	normal;
	t_vec3	params[4];

	scale = 0.5;
	params[0] = vec3_create(1, 0, 0);
	normal = hit_pt->normal_vec;
	if (fabs(normal.y) < 0.9)
		params[0] = vec3_create(0,1,0);
	params[1] = vec3_normalize(vec3_cross_product(params[0], normal));
	params[2] = vec3_normalize(vec3_cross_product(params[1], normal));
	params[3] = vec3_substract(hit_pt->pt, plane->center);
	uv[0] = vec3_dot_product(params[1], params[3]) * scale;
	uv[1] = vec3_dot_product(params[2], params[3]) * scale;
	return (uv_pattern_at(width, height, uv[0], uv[1]));
}

t_color	pl_pattern_color(int width, int height, t_hit_pt *hit_pt)
{
	t_color	color;
	t_plane	*plane;
	int		parity;

	plane = hit_pt->shape->plane;
	color = create_color(0, 0, 0);
	if (!plane)
		return (color);
	parity = pl_uv_pattern_at(width, height, hit_pt, plane);
	if (parity)
		color = create_color(255, 255, 255);
	return (color);
}

int	cy_uv_pattern_at(int width, int height, t_hit_pt *hit_pt, t_cylinder* cylinder)
{
	double	uv[2];
	t_vec3	axis;
	t_vec3	pt;
	double theta;

	pt = vec3_substract(hit_pt->pt, cylinder->center);
	axis = cylinder->orientation;
	theta = atan2(pt.x, pt.z);
	uv[0] = theta / (2.0 * PI);
	uv[0] = 1 - (uv[0] + 0.5);
	uv[1] = pt.y / height;
	return (uv_pattern_at(width, height, uv[0], uv[1]));
}

t_color	cy_pattern_color(int width, int height, t_hit_pt *hit_pt)
{
	t_color		color;
	t_cylinder	*cylinder;
	int			parity;

	cylinder = hit_pt->shape->cylinder;
	color = create_color(0, 0, 0);
	if (!cylinder)
		return (color);
	parity  = cy_uv_pattern_at(width, height, hit_pt, cylinder);
	if (parity)
		color = create_color(255, 255, 255);
	return (color);
}

int	co_uv_pattern_at(int width, int height, t_hit_pt *hit_pt, t_cone* cone)
{
	double	uv[2];
	t_vec3	axis;
	t_vec3	pt;
	double theta;

	pt = vec3_substract(hit_pt->pt, cone->vertex);
	theta = atan2(pt.y, pt.x);
	axis = cone->axis;
	uv[0] = theta / (2.0 * PI);
	uv[0] = 1 - (uv[0] + 0.5);
	uv[1] = pt.y / height;
	if (1 - fabs(hit_pt->normal_vec.y) < 0.3)
		uv[1] = pt.z / height;
	return (uv_pattern_at(width, height, uv[0], uv[1]));
}

t_color	co_pattern_color(int width, int height, t_hit_pt *hit_pt)
{
	t_color		color;
	t_cone	*cone;
	int			parity;

	cone = hit_pt->shape->cone;
	color = create_color(0, 0, 0);
	if (!cone)
		return (color);
	parity  = co_uv_pattern_at(width, height, hit_pt, cone);
	if (parity)
		color = create_color(255, 255, 255);
	return (color);
}

t_color pattern_color(int width, int height, t_hit_pt *hit_pt)
{
    t_color     color;
    t_shape*    shape;

    shape =  hit_pt->shape;
    color = create_color(0, 0, 0);
    if (!shape)
        return (color);
    if (shape->sphere)
        color = sp_pattern_color(width, height, hit_pt);
	else if (shape->plane)
		color = pl_pattern_color(width, height, hit_pt);
	else if (shape->cylinder)
		color = cy_pattern_color(width, height, hit_pt);
	else if (shape->cone)
		color = co_pattern_color(width, height, hit_pt);
    return (color);
}
