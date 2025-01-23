/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   image_plane.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: trazanad <trazanad@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/12 09:54:34 by trazanad          #+#    #+#             */
/*   Updated: 2025/01/23 15:22:08 by trazanad         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

double   get_aspect_ratio(void)
{
    return ((double)WIN_WIDTH / (double)WIN_HEIGHT);
}

double   get_x_projected(int x, int fov)
{
    double   aspect_ratio;
    double	x_image_plane;

    aspect_ratio = get_aspect_ratio();
    x_image_plane = (2.0f * (x + 0.5f) / WIN_WIDTH) - 1.0f;
    x_image_plane *= aspect_ratio * tan((PI * fov) / (180.0f * 2.0f));
    return (x_image_plane);
}

double get_y_projected(int y, int fov)
{
    double aspect_ratio;
    double viewport_height;
    double viewport_width;

    aspect_ratio = get_aspect_ratio();
    viewport_height = 2.0 * tan((fov * PI / 180.0) / 2.0);
    viewport_width = viewport_height / aspect_ratio;
    return ((1.0 - 2.0 * (y/ (double)WIN_HEIGHT)) * viewport_height / 2.0);
}
