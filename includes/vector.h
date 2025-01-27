/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   vector.h                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: trazanad <trazanad@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/09 09:32:26 by trazanad          #+#    #+#             */
/*   Updated: 2025/01/27 10:56:29 by trazanad         ###   ########.fr       */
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
double   vec3_norm(t_vec3 vector);
t_vec3  vec3_normalize(t_vec3 vector);
t_vec3  vec3_add(t_vec3 u, t_vec3 v);
t_vec3  vec3_substract(t_vec3 u, t_vec3 v);
t_vec3  vec3_multiply(t_vec3 u, t_vec3 v);
t_vec3  vec3_scalar_mult(t_vec3 u, double k);
t_vec3  vec3_divide(t_vec3 u, t_vec3 v);
t_vec3 vec3_cross_product(t_vec3 u, t_vec3 v);
void    vec3_print(t_vec3 vector);

#endif