/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   shape.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: trazanad <trazanad@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/23 11:17:27 by trazanad          #+#    #+#             */
/*   Updated: 2025/02/01 09:55:45 by trazanad         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef SHAPE_H

# define SHAPE_H

# include "color.h"
# include "vector.h"

typedef struct s_sphere
{
	t_vec3				center;
	double				radius;
	t_color				color;
	struct s_sphere		*next;
}						t_sphere;

typedef struct s_cylinder
{
	t_vec3				center;
	t_vec3				orientation;
	double				radius;
	double				height;
	t_color				color;
	struct s_cylinder	*next;
}						t_cylinder;

typedef struct s_plane
{
	t_vec3				center;
	t_vec3				orientation;
	t_color				color;
	struct s_plane		*next;
}						t_plane;

typedef struct s_shape
{
	t_sphere			*sphere;
	t_cylinder			*cylinder;
	t_plane				*plane;
}						t_shape;

#endif
