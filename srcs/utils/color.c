/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   color.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: trazanad <trazanad@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/07/07 21:03:33 by trazanad          #+#    #+#             */
/*   Updated: 2025/01/23 15:22:08 by trazanad         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

int	get_color_from_trgb(int t, int r, int g, int b)
{
	return (t << 24 | r << 16 | g << 8 | b);
}

int	*get_trgb_from_color(int color)
{
	int	*trgb;

	trgb = malloc(sizeof(int) * 4);
	if (!trgb)
		return (0);
	trgb[0] = (color >> 24) & 0xFF;
	trgb[1] = (color >> 16) & 0xFF;
	trgb[2] = (color >> 8) & 0xFF;
	trgb[3] = color & 0xFF;
	return (trgb);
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
