/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   shape_bonus.h                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: trazanad <trazanad@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/23 11:17:27 by trazanad          #+#    #+#             */
/*   Updated: 2025/02/04 10:26:45 by trazanad         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef SHAPE_BONUS_H

# define SHAPE_BONUS_H

# include "color_bonus.h"
# include "vector_bonus.h"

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

typedef struct s_cone
{
	t_vec3				vertex;
	t_vec3				axis;
	int					angle;
	double				height;
	t_color				color;
	struct s_cone		*next;
}						t_cone;

typedef struct s_shape
{
	t_sphere			*sphere;
	t_cylinder			*cylinder;
	t_plane				*plane;
	t_cone				*cone;
}						t_shape;

#endif
