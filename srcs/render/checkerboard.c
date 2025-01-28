/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   checkerboard.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: trazanad <trazanad@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/28 13:56:42 by trazanad          #+#    #+#             */
/*   Updated: 2025/01/28 14:03:44 by trazanad         ###   ########.fr       */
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
		color = create_color(225,92,35);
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
    return (color);
}
