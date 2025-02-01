/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   hooks0.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: trazanad <trazanad@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/14 13:50:35 by trazanad          #+#    #+#             */
/*   Updated: 2025/02/01 09:33:19 by trazanad         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

int	click_light(t_scene *scene)
{
	scene->select_camera = 0;
	scene->select_light = 1;
	if (scene->selected_obj)
	{
		scene->selected_obj->cylinder = NULL;
		scene->selected_obj->plane = NULL;
		scene->selected_obj->sphere = NULL;
	}
	return (0);	
}

int	translate_light(t_scene *scene, t_vec3 (*f)(t_vec3, double), double param)
{
	t_vec3  new_pos;

    if (camera_selected(scene) || scene->select_light == 0)
        return (1);
    new_pos = f(scene->data->light->position, param);
	scene->data->light->position = new_pos;
	reset_img(scene);
	return (0);
}

int apply_z_translation(t_scene* scene, int keycode)
{
    if (keycode == 65451)
	{
		translate_camera(scene, translate_z, DELTA);
		translate_shape(scene, translate_z, DELTA);
		translate_light(scene, translate_z, DELTA);
	}
	else if (keycode == 65453)
	{
		translate_camera(scene, translate_z, -DELTA);
		translate_shape(scene, translate_z, -DELTA);
		translate_light(scene, translate_z, -DELTA);
	}
    return (0);
}

void	apply_translation(t_scene *scene, int keycode)
{
    if (keycode == XK_Left)
	{
		translate_camera(scene, translate_x, -DELTA);
		translate_shape(scene, translate_x, -DELTA);
		translate_light(scene, translate_x, -DELTA);
	}
	else if (keycode == XK_Right)
	{
		translate_camera(scene, translate_x, DELTA);
		translate_light(scene, translate_x, DELTA);
		translate_shape(scene, translate_x, DELTA);
	}
	else if (keycode == XK_Up)
	{
		translate_camera(scene, translate_y, -DELTA);
		translate_shape(scene, translate_y, -DELTA);
		translate_light(scene, translate_y, -DELTA);
	}
	else if (keycode == XK_Down)
	{
		translate_camera(scene, translate_y, DELTA);
		translate_shape(scene, translate_y, DELTA);
		translate_light(scene, translate_y, DELTA);
	}
    apply_z_translation(scene, keycode);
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

