/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_var.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: trazanad <trazanad@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/17 08:34:13 by trazanad          #+#    #+#             */
/*   Updated: 2025/01/27 09:46:16 by trazanad         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

t_shape*	init_selected_obj()
{
	t_shape*	shape;

	shape = malloc(sizeof(t_shape));
	if (!shape)
		return (NULL);
	shape->cylinder = NULL;
	shape->sphere = NULL;
	shape->plane = NULL;
	shape->cone = NULL;
	return (shape);
}

t_hit_pt*	init_hit_pt()
{
	t_hit_pt*	hit_pt;

	hit_pt = malloc(sizeof(t_hit_pt));
	if (!hit_pt)
		return (NULL);
	hit_pt->distance = -1;
	hit_pt->shape = init_selected_obj();
	hit_pt->type = -1;
	hit_pt->pt = vec3_create(0, 0, 0);
	hit_pt->normal_vec = vec3_create(0, 0, 0);
	return (hit_pt);
}

void	free_hit_pt(t_hit_pt* hit_pt)
{
	if (!hit_pt)
		return ;
	if (hit_pt->shape)
		free(hit_pt->shape);
	free(hit_pt);
	hit_pt = NULL;
}

