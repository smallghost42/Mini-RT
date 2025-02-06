/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   hooks3_bonus.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: trazanad <trazanad@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/01 10:42:27 by trazanad          #+#    #+#             */
/*   Updated: 2025/02/06 08:54:11 by trazanad         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt_bonus.h"

int	camera_selected(t_scene *scene)
{
	int		selected;
	t_shape	*select_obj;

	if (scene->select_camera == 0)
		return (0);
	select_obj = scene->selected_obj;
	selected = select_obj->sphere || select_obj->plane || select_obj->cylinder
		|| select_obj->cone;
	return (!selected);
}

int	click_light(t_scene *scene)
{
	int	last_val;
	int	light_count;

	light_count = scene->light_nb;
	scene->select_camera = 0;
	scene->select_light += 1;
	last_val = scene->select_light;
	scene->select_light = scene->select_light % (light_count + 1);
	if (last_val != 0 && scene->select_light == 0)
		scene->select_light = 1;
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

int	apply_bump(t_scene *scene)
{
	if (camera_selected(scene) || scene->select_light)
		return (1);
	if (!scene->bump_image)
	{
		scene->bump = 0;
		return (1);
	}
	scene->bump = !scene->bump;
	reset_img(scene);
	return (0);
}

int	translate_light(t_scene *scene, t_vec3 (*f)(t_vec3, double), double param)
{
	int		index;
	t_light	*light;
	t_vec3	new_pos;

	if (camera_selected(scene) || scene->select_light == 0)
		return (1);
	index = scene->select_light;
	light = scene->data->light;
	while (light != NULL && index != 0)
	{
		index--;
		if (index == 0)
			break ;
		light = light->next;
	}
	new_pos = f(light->position, param);
	light->position = new_pos;
	reset_img(scene);
	return (0);
}
