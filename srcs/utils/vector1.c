/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   vector1.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: trazanad <trazanad@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/09 09:31:54 by trazanad          #+#    #+#             */
/*   Updated: 2025/01/17 08:41:09 by trazanad         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

t_vec3  vec3_add(t_vec3 u, t_vec3 v)
{
    return (vec3_create(u.x + v.x, u.y + v.y, u.z + v.z));
}

t_vec3  vec3_substract(t_vec3 u, t_vec3 v)
{
    return (vec3_create(u.x - v.x, u.y - v.y, u.z - v.z));
}

t_vec3  vec3_multiply(t_vec3 u, t_vec3 v)
{
    return (vec3_create(u.x * v.x, u.y * v.y, u.z * v.z));
}

t_vec3  vec3_scalar_mult(t_vec3 u, float k)
{
    return (vec3_create(u.x * k, u.y * k, u.z * k));
}

t_vec3  vec3_divide(t_vec3 u, t_vec3 v)
{
    float   x;
    float   y;
    float   z;

    x = 0;
    y = 0;
    z = 0;
    if (v.x != 0)
        x = u.x / v.x;
    if (v.y != 0)
        y = u.y / v.y;
    if (v.z != 0)
        z = u.z / v.z;
    return (vec3_create(x, y, z));
}
