/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   checkerboard_utils_bonus.c                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: trazanad <trazanad@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/28 13:56:42 by trazanad          #+#    #+#             */
/*   Updated: 2025/02/04 10:29:40 by trazanad         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt_bonus.h"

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

int	cy_uv_pattern_at(int width, int height, t_hit_pt *hit_pt,
		t_cylinder *cylinder)
{
	double	uv[2];
	t_vec3	axis;
	t_vec3	pt;
	double	theta;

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
	parity = cy_uv_pattern_at(width, height, hit_pt, cylinder);
	if (parity)
		color = create_color(255, 255, 255);
	return (color);
}

int	co_uv_pattern_at(int width, int height, t_hit_pt *hit_pt, t_cone *cone)
{
	double	uv[2];
	t_vec3	axis;
	t_vec3	pt;
	double	theta;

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
	t_color	color;
	t_cone	*cone;
	int		parity;

	cone = hit_pt->shape->cone;
	color = create_color(0, 0, 0);
	if (!cone)
		return (color);
	parity = co_uv_pattern_at(width, height, hit_pt, cone);
	if (parity)
		color = create_color(255, 255, 255);
	return (color);
}
