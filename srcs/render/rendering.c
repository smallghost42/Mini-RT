/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   rendering.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: trazanad <trazanad@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/08 07:40:16 by trazanad          #+#    #+#             */
/*   Updated: 2025/01/27 14:40:26 by trazanad         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"
 
int	get_object_color(t_data* data, t_ray ray, t_hit_pt** hit_pt)
{
	int	color;
	int	is_shadowed;
	double	shadow_coef;

	color = 0;
	shadow_coef = 1.0;
	if (is_obj_shadowed(data, ray, hit_pt))
		shadow_coef = 0.5;
	color = get_shade_lighting(data, ray, *hit_pt, shadow_coef);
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

int	pixel_color(t_data *data, t_ray ray, t_hit_pt** hit_pt)
{
	int			color;
	double		distance;
	t_shape		**visible_obj;

	visible_obj = &((*hit_pt)->shape);
	distance = get_object_distance(data, ray, visible_obj);
	if (distance == INFINITY || distance < 0)
		return (-1);
	update_hit_pt(hit_pt, distance, ray, data->light);
	color = get_object_color(data, ray, hit_pt);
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
			color = pixel_color(scene->data, ray, &(scene->hit_pt));
			if (color > -1)
            	my_mlx_pixel_put(scene, coord[0], coord[1], color);
			coord[1]++;
		}
		coord[0]++;
	}
	return (0);
}
