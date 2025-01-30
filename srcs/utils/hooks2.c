/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   hooks2.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: trazanad <trazanad@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/23 16:02:13 by trazanad          #+#    #+#             */
/*   Updated: 2025/01/27 17:26:47 by trazanad         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

int	resize_cone(t_scene *scene, int r)
{
	t_shape*    select_obj;

	select_obj = scene->selected_obj;
	if (select_obj->cone)
	{
		select_obj->cone->angle += r;
		if (select_obj->cone->angle >= 85)
			select_obj->cone->angle = 85;
		if (select_obj->cone->angle < EPSILON)
			select_obj->cone->angle = 0;
		reset_img(scene);
	}
	return (0);	
}

int	resize_radius(t_scene *scene, int r)
{
	t_shape*    select_obj;

	select_obj = scene->selected_obj;
	if (!select_obj)
		return (1);
	if (select_obj->sphere)
	{
		select_obj->sphere->radius += r * 0.5;
		if (select_obj->sphere->radius < EPSILON)
			select_obj->sphere->radius = 0;
		reset_img(scene);
	}
	else if (select_obj->cylinder)
	{
		select_obj->cylinder->radius += r * 0.5;
		if (select_obj->cylinder->radius < EPSILON)
			select_obj->cylinder->radius = 0;
		reset_img(scene);
	}
	else
		resize_cone(scene, r);	
	return (0);
}

int	resize_height(t_scene *scene, int r)
{
	t_shape*    select_obj;

	select_obj = scene->selected_obj;
	if (select_obj->cylinder)
    {
		select_obj->cylinder->height += r * 0.5;
		if (select_obj->cylinder->height < EPSILON)
			select_obj->cylinder->height = 0;
		reset_img(scene);
	}
	else if (select_obj->cone)
    {
		select_obj->cone->height += r * 0.5;
		if (select_obj->cone->height < EPSILON)
			select_obj->cone->height = 0;
		reset_img(scene);
	}
	return (0);
}

int	apply_resize(t_scene *scene, int keycode)
{
	int	r;

    if (camera_selected(scene))
        return (1);
	r = scene->reverse;
	if (keycode == XK_w)
		resize_radius(scene, r);
	else if (keycode == XK_h)
		resize_height(scene, r);
	return (0);
}
