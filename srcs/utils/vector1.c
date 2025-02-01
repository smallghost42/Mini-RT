/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   vector1.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: trazanad <trazanad@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/09 09:31:54 by trazanad          #+#    #+#             */
/*   Updated: 2025/02/01 09:17:38 by trazanad         ###   ########.fr       */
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

t_vec3  vec3_scalar_mult(t_vec3 u, double k)
{
    return (vec3_create(u.x * k, u.y * k, u.z * k));
}
