/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   color_bonus.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: trazanad <trazanad@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/07/07 21:03:33 by trazanad          #+#    #+#             */
/*   Updated: 2025/02/05 15:25:53 by trazanad         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt_bonus.h"

t_color	create_color(int r, int g, int b)
{
	t_color	color;

	color.t = 1;
	color.r = r;
	color.g = g;
	color.b = b;
	return (color);
}

t_color	split_color(int color)
{
	t_color	c;

	c.t = (color >> 24) & 0xFF;
	c.r = (color >> 16) & 0xFF;
	c.g = (color >> 8) & 0xFF;
	c.b = color & 0xFF;
	return (c);
}

int	join_color(t_color color)
{
	return (color.t << 24 | color.r << 16 | color.g << 8 | color.b);
}

t_color	color_scalar_mult(t_color color, double k)
{
	t_color	c;

	c.t = 1;
	c.r = roundf(color.r * k);
	c.g = roundf(color.g * k);
	c.b = roundf(color.b * k);
	return (c);
}

t_color	get_default_color(t_shape *shape)
{
	t_color	color;

	color = create_color(0, 0, 0);
	if (!shape)
		return (color);
	if (shape->plane)
		color = shape->plane->color;
	else if (shape->sphere)
		color = shape->sphere->color;
	else if (shape->cylinder)
		color = shape->cylinder->color;
	else if (shape->cone)
		color = shape->cone->color;
	return (color);
}
