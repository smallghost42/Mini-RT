/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   color.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: trazanad <trazanad@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/07/07 21:03:33 by trazanad          #+#    #+#             */
/*   Updated: 2025/01/29 14:37:53 by trazanad         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

t_color create_color(int r, int g, int b)
{
    t_color color;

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

	c.r = roundf(color.r * k);
	c.g = roundf(color.g * k);
	c.b = roundf(color.b * k);
	return (c);
}
