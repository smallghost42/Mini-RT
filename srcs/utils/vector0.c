/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   vector0.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: trazanad <trazanad@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/17 08:36:49 by trazanad          #+#    #+#             */
/*   Updated: 2025/01/23 15:22:08 by trazanad         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

t_vec3  vec3_create(double x, double y, double z)
{
    t_vec3  vector;

    vector.x = x;
    vector.y = y;
    vector.z = z;
    return (vector);
}

double   vec3_get_norm(t_vec3 vector)
{
    double   sum;

    sum = vector.x * vector.x + vector.y * vector.y + vector.z * vector.z;
    return (sqrt(sum));
}

t_vec3  vec3_get_normalize(t_vec3 vector)
{
    double   vector_norm;

    vector_norm = vec3_get_norm(vector);
    return (vec3_scalar_mult(vector, 1.0f / vector_norm));
}

double   vec3_dot_product(t_vec3 u, t_vec3 v)
{
    return (u.x * v.x + u.y * v.y + u.z * v.z);
}

t_vec3 vec3_cross_product(t_vec3 u, t_vec3 v)
{
    t_vec3 vector;

    vector.x = u.y * v.z - u.z * v.y;
    vector.y = u.z * v.x - u.x * v.z;
    vector.z = u.x * v.y - u.y * v.x;

    return vector;
}

void    vec3_print(t_vec3 vector)
{
    printf("(x = %f, y = %f, z = %f)\n", vector.x, vector.y, vector.z);
}

t_vec3  *vec3_allocate(double x, double y, double z)
{
    t_vec3  *vector;

    vector = malloc(sizeof(t_vec3));
    if (!vector)
        return (NULL);
    vector->x = x;
    vector->y = y;
    vector->z = z;
    return (vector);
}
