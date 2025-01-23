/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   vector.h                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: trazanad <trazanad@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/09 09:32:26 by trazanad          #+#    #+#             */
/*   Updated: 2025/01/23 15:22:08 by trazanad         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef VECTOR_H

#define VECTOR_H

typedef struct s_color
{
    int t;
    int r;
    int g;
    int b;
}   t_color;

typedef struct s_vec3
{
    double   x;
    double   y;
    double   z;
}   t_vec3;

t_vec3  *vec3_allocate(double x, double y, double z);
t_vec3  vec3_create(double x, double y, double z);
double   vec3_dot_product(t_vec3 u, t_vec3 v);
double   vec3_get_norm(t_vec3 vector);
t_vec3  vec3_get_normalize(t_vec3 vector);
t_vec3  vec3_add(t_vec3 u, t_vec3 v);
t_vec3  vec3_substract(t_vec3 u, t_vec3 v);
t_vec3  vec3_multiply(t_vec3 u, t_vec3 v);
t_vec3  vec3_scalar_mult(t_vec3 u, double k);
t_vec3  vec3_divide(t_vec3 u, t_vec3 v);
t_vec3 vec3_cross_product(t_vec3 u, t_vec3 v);

#endif