/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   rendering.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: trazanad <trazanad@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/08 07:40:16 by trazanad          #+#    #+#             */
/*   Updated: 2025/01/29 14:32:32 by trazanad         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"
 
int	get_object_color(t_data* data, t_ray ray, t_hit_pt** hit_pt)
{
	int		color;
	int		is_shadowed;
	int		sh_intensity;
	double	shadow_coef;

	color = 0;
	shadow_coef = 1.0;
	sh_intensity = is_obj_shadowed(data, ray, hit_pt);
	if (sh_intensity)
		shadow_coef = 0.7 / sh_intensity; //to ameliore
	color = get_multi_shade(data, ray, hit_pt, shadow_coef);
	return (color);
}

void	update_hit_pt(t_hit_pt** hit_pt, double distance, t_ray ray, t_light *light)
{
	t_shape* shape;

	(*hit_pt)->distance = distance;
	shape = (*hit_pt)->shape;
	(*hit_pt)->pt = ray_intersection_pt(ray, distance);
	if (shape->plane)
		(*hit_pt)->normal_vec = plane_normal_vec(shape->plane, light);
	else if (shape->sphere)
		(*hit_pt)->normal_vec = sphere_normal_vec(ray, distance, shape->sphere);
	else if (shape->cylinder)
		(*hit_pt)->normal_vec = cylinder_normal_vec(ray, shape->cylinder, distance, light);
	else if (shape->cone)
		(*hit_pt)->normal_vec = cone_normal_vec(ray, shape->cone, distance, light);
}

void	apply_texture(t_scene *scene)
{
	int		 mod;
	t_shape* shape;

	shape = scene->selected_obj;
	if (shape->sphere)
		shape->sphere->color = pattern_color(30, 30, scene->hit_pt);
	else if (shape->plane)
		shape->plane->color = pattern_color(2, 2, scene->hit_pt);
	else if (shape->cylinder)
		shape->cylinder->color = pattern_color(50, 50, scene->hit_pt);
	else if (shape->cone)
		shape->cone->color = pattern_color(70, 70, scene->hit_pt);
}

t_color	get_default_color(t_shape	*shape)
{
	t_color	color;

	color = split_color(0);
	if (shape->plane)
		color = shape->plane->color;
	else if (shape->sphere)
		color = shape->sphere->color;
	else if (shape->cylinder)
		color = shape->cylinder->color;
	else if (shape->cone)
		color = shape->cone->color;
	return (color);
}

void	restore_color(t_shape *shape, t_color color)
{
	if (shape->plane)
		shape->plane->color = color;
	else if (shape->sphere)
		shape->sphere->color = color;
	else if (shape->cylinder)
		shape->cylinder->color = color;
	else if (shape->cone)
		shape->cone->color = color;
}

int	pixel_color(t_scene *scene, t_ray ray, t_hit_pt** hit_pt)
{
	int			color;
	t_color		default_color;
	t_data		*data;
	double		distance;
	t_shape		**visible_obj;

	visible_obj = &((*hit_pt)->shape);
	data = scene->data;
	distance = get_object_distance(data, ray, visible_obj);
	if (distance == INFINITY || distance < 0)
		return (-1);
	update_hit_pt(hit_pt, distance, ray, data->light);
	default_color = split_color(0); //create_color
	if (scene->texture)
		default_color = get_default_color(scene->selected_obj);
	if (scene->texture)
		apply_texture(scene);
	color = get_object_color(data, ray, hit_pt);
	if (scene->texture)
		restore_color(scene->selected_obj, default_color);
	return (color);
}

int render_scene(t_scene *scene)
{
	int			color;
	int			coord[2];
	t_ray		ray;

	coord[0] = 0;
	color = 0;
	while (coord[0] < WIN_WIDTH)
	{
		coord[1] = 0;
		while (coord[1] < WIN_HEIGHT)
		{
			ray = visibility_ray(scene->data, coord);
			color = pixel_color(scene, ray, &(scene->hit_pt));
			if (color > -1)
            	my_mlx_pixel_put(scene, coord[0], coord[1], color);
			coord[1]++;
		}
		coord[0]++;
	}
	return (0);
}
