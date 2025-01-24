/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   hooks0.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: trazanad <trazanad@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/14 13:50:35 by trazanad          #+#    #+#             */
/*   Updated: 2025/01/23 16:02:28 by trazanad         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

int apply_z_translation(t_scene* scene, int keycode)
{
    if (keycode == 65451)
	{
		translate_camera(scene, translate_z, DELTA);
		translate_shape(scene, translate_z, DELTA);
	}
	else if (keycode == 65453)
	{
		translate_camera(scene, translate_z, -DELTA);
		translate_shape(scene, translate_z, -DELTA);
	}
    return (0);
}

int apply_translation(t_scene *scene, int keycode)
{
    if (keycode == XK_Left)
	{
		translate_camera(scene, translate_x, -DELTA);
		translate_shape(scene, translate_x, -DELTA);
	}
	else if (keycode == XK_Right)
	{
		translate_camera(scene, translate_x, DELTA);
		translate_shape(scene, translate_x, DELTA);
	}
	else if (keycode == XK_Up)
	{
		translate_camera(scene, translate_y, -DELTA);
		translate_shape(scene, translate_y, -DELTA);
	}
	else if (keycode == XK_Down)
	{
		translate_camera(scene, translate_y, DELTA);
		translate_shape(scene, translate_y, DELTA);
	}
    apply_z_translation(scene, keycode);
    return (0);
}

int apply_rotation(t_scene* scene, int keycode)
{
	int	r;

	r = scene->reverse;
    if (keycode == XK_x)
	{
		rotate_camera(scene, rotate_x, r * THETA);
		rotate_shape(scene, rotate_x, r * THETA);
	}
	else if (keycode == XK_y)
	{
		rotate_camera(scene, rotate_y, r * THETA);
		rotate_shape(scene, rotate_y, r * THETA);
	}
	else if (keycode == XK_z)
	{
		rotate_camera(scene, rotate_z, r * THETA);
		rotate_shape(scene, rotate_z, r * THETA);
	}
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
