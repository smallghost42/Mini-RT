/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   hooks1.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: trazanad <trazanad@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/17 09:20:15 by trazanad          #+#    #+#             */
/*   Updated: 2025/01/28 13:23:24 by trazanad         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

int camera_selected(t_scene *scene)
{
    int     selected;
    t_shape *select_obj;

    if (scene->select_camera == 0)
        return (0);
    select_obj = scene->selected_obj;
    selected = select_obj->sphere || select_obj->plane || select_obj->cylinder || select_obj->cone;
    return (!selected);
}

int	translate_camera(t_scene *scene, t_vec3 (*f)(t_vec3, double), double param)
{
	t_vec3  new_pos;

    if (!camera_selected(scene))
        return (1);
    new_pos = f(scene->data->camera->position, param);
	scene->data->camera->position = new_pos;
	reset_img(scene);
	return (0);
}

int	rotate_camera(t_scene *scene, t_vec3 (*f)(t_vec3, double), double param)
{
	t_vec3  new_orientation;

    if (!camera_selected(scene))
        return (1);
    new_orientation = f(scene->data->camera->orientation, param);
	scene->data->camera->orientation = new_orientation;
	reset_img(scene);
	return (0);
}

int translate_cone(t_scene *scene, t_vec3 (*f)(t_vec3, double), double param)
{
    t_vec3      new_pos;
    t_shape*    select_obj;

    select_obj = scene->selected_obj;
    if (select_obj->cone)
    {
        new_pos = f(select_obj->cone->vertex, param);
        select_obj->cone->vertex = new_pos;
    }
    else if (select_obj->plane)
    {
        new_pos = f(select_obj->plane->center, param);
        select_obj->plane->center = new_pos;
    }
}

int translate_shape(t_scene *scene, t_vec3 (*f)(t_vec3, double), double param)
{
    t_vec3      new_pos;
    t_shape*    select_obj;

    if (camera_selected(scene) || scene->select_light)
        return (1);
    select_obj = scene->selected_obj;
    if (select_obj->sphere)
    {
        new_pos = f(select_obj->sphere->center, param);
        select_obj->sphere->center = new_pos;
    }
    else if (select_obj->cylinder)
    {
        new_pos = f(select_obj->cylinder->center, param);
        select_obj->cylinder->center = new_pos;
    }
    else
        translate_cone(scene, f, param);
	reset_img(scene);
    return (0);
}

int rotate_shape(t_scene *scene, t_vec3 (*f)(t_vec3, double), double param)
{
    t_vec3      new_orientation;
    t_shape*    select_obj;

    if (camera_selected(scene) || scene->select_light)
        return (1);
    select_obj = scene->selected_obj;
    if (select_obj->cylinder)
    {
        new_orientation = f(select_obj->cylinder->orientation, param);
        select_obj->cylinder->orientation = new_orientation;
    }
    else if (select_obj->cone)
    {
        new_orientation = f(select_obj->cone->axis, param);
        select_obj->cone->axis = new_orientation;
    }
    else if (select_obj->plane)
    {
        new_orientation = f(select_obj->plane->orientation, param);
        select_obj->plane->orientation = new_orientation;
    }
	reset_img(scene);
    return (0);
}
