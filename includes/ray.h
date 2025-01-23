/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ray.h                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: trazanad <trazanad@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/12 09:48:01 by trazanad          #+#    #+#             */
/*   Updated: 2025/01/23 15:22:08 by trazanad         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef RAY_H

#define RAY_H

#include "vector.h"

typedef struct s_scene t_scene;

typedef struct s_ray
{
    t_vec3  origin;
    t_vec3  direction;
}   t_ray;

t_ray   *ray_allocate(t_vec3 origin, t_vec3 direction);
t_ray   ray_create(t_vec3 origin, t_vec3 direction);
t_vec3  get_intersection(t_ray ray, double ray_param);

#endif
