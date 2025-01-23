/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   transformation1.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: trazanad <trazanad@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/17 08:52:02 by trazanad          #+#    #+#             */
/*   Updated: 2025/01/23 15:22:08 by trazanad         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

t_vec3  translate_x(t_vec3  u, double k)
{
    return (vec3_create(u.x + k, u.y, u.z));    
}

t_vec3  translate_y(t_vec3  u, double k)
{
    return (vec3_create(u.x, u.y + k, u.z));    
}

t_vec3  translate_z(t_vec3  u, double k)
{
    return (vec3_create(u.x, u.y, u.z + k));    
}
