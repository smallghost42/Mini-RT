/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   hooks2.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: trazanad <trazanad@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/23 16:02:13 by trazanad          #+#    #+#             */
/*   Updated: 2025/02/01 09:33:27 by trazanad         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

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

int	on_keydown(int keycode, t_scene *scene)
{
	if (keycode == XK_Escape)
		on_destroy(scene);
	else if (keycode == XK_r)
	{
		scene->reverse *= -1;
		return (0);
	}
	else if (keycode == XK_c)
	{
		scene->selected_obj->cylinder = NULL;
		scene->selected_obj->sphere = NULL;
		scene->selected_obj->plane = NULL;
		scene->select_camera = 1;
	}
	else if (keycode == XK_l)
		click_light(scene);
	apply_translation(scene, keycode);
	apply_rotation(scene, keycode);
	apply_resize(scene, keycode);
	return (0);
}

int mouse_hook(int button, int x, int y, void *param)
{
	select_object(x, y, (t_scene *)param);
	reset_img((t_scene *)param);
    return (0);
}
