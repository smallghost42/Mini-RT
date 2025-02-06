/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_var_bonus.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: trazanad <trazanad@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/17 08:34:13 by trazanad          #+#    #+#             */
/*   Updated: 2025/02/06 15:37:53 by trazanad         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt_bonus.h"

t_shape	*init_selected_obj(void)
{
	t_shape	*shape;

	shape = malloc(sizeof(t_shape));
	if (!shape)
		return (NULL);
	shape->cylinder = NULL;
	shape->sphere = NULL;
	shape->plane = NULL;
	shape->cone = NULL;
	return (shape);
}

t_hit_pt	*init_hit_pt(void)
{
	t_hit_pt	*hit_pt;

	hit_pt = malloc(sizeof(t_hit_pt));
	if (!hit_pt)
		return (NULL);
	hit_pt->distance = -1;
	hit_pt->shape = init_selected_obj();
	hit_pt->pt = vec3_create(0, 0, 0);
	hit_pt->normal_vec = vec3_create(0, 0, 0);
	return (hit_pt);
}

void	free_hit_pt(t_hit_pt *hit_pt)
{
	if (!hit_pt)
		return ;
	if (hit_pt->shape)
		free(hit_pt->shape);
	free(hit_pt);
	hit_pt = NULL;
}

void	init_visible_obj(t_shape **visible_obj)
{
	(*visible_obj)->plane = NULL;
	(*visible_obj)->sphere = NULL;
	(*visible_obj)->cylinder = NULL;
	(*visible_obj)->cone = NULL;
}

void	update_hit_pt(t_scene *scene, t_hit_pt **hit_pt, t_ray ray,
		t_light *light)
{
	double	distance;
	t_shape	*shape;

	shape = (*hit_pt)->shape;
	distance = (*hit_pt)->distance;
	if (!shape)
		return ;
	if (shape->plane)
		(*hit_pt)->normal_vec = plane_normal_vec(shape->plane, light);
	else if (shape->sphere)
		(*hit_pt)->normal_vec = sp_bump_normal_vec(scene, ray, distance);
	else if (shape->cylinder)
		(*hit_pt)->normal_vec = cylinder_normal_vec(ray, shape->cylinder,
				distance, light);
	else if (shape->cone)
		(*hit_pt)->normal_vec = cone_normal_vec(ray, shape->cone, distance,
				light);
}
