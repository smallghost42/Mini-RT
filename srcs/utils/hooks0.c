/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   hooks0.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: trazanad <trazanad@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/14 13:50:35 by trazanad          #+#    #+#             */
/*   Updated: 2025/01/29 15:25:32 by trazanad         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

int	translate_light(t_scene *scene, t_vec3 (*f)(t_vec3, double), double param)
{
	int		index;
	t_light *light;
	t_vec3  new_pos;

    if (camera_selected(scene) || scene->select_light == 0)
        return (1);
	index = scene->select_light;
	light = scene->data->light;
	while (light && index)
	{
		index--;
		if (index == 0)
			break;
		light = light->next;
	}
    new_pos = f(light->position, param);
	light->position = new_pos;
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

int	click_light(t_scene *scene)
{
	int	light_count;

	light_count = scene->light_nb;
	scene->select_camera = 0;
	scene->select_light += 1;
	scene->select_light  = scene->select_light % (light_count + 1);
	if (scene->selected_obj)
	{
		scene->selected_obj->cylinder = NULL;
		scene->selected_obj->plane = NULL;
		scene->selected_obj->sphere = NULL;
		scene->selected_obj->cone = NULL;
	}
	return (0);	
}

int	change_texture(t_scene *scene)
{
	if (camera_selected(scene) || scene->select_light)
        return (1);
	scene->texture = !scene->texture;
	reset_img(scene);
	return (0);
}

int	on_keydown(int keycode, t_scene *scene)
{
	if (keycode == XK_Escape)
		on_destroy(scene);
	else if (keycode == XK_t)
		change_texture(scene);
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
		scene->selected_obj->cone = NULL;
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
