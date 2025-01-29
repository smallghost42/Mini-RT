/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   shadowing.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: trazanad <trazanad@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/09 09:13:48 by trazanad          #+#    #+#             */
/*   Updated: 2025/01/29 15:18:14 by trazanad         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

int sphere_shadow(t_sphere* spheres, t_ray ray, double distance, t_shape* shape)
{
    double d;
    double radius;
    t_vec3 center;
    t_sphere* sphere_next;

    while (spheres)
    {
		if (shape->sphere != NULL && shape->sphere == spheres)
        	spheres = spheres->next;
		if (spheres == NULL)
			break;
        center = spheres->center;
        radius = spheres->radius;
        d = sphere_ray_hit_distance(ray, center, radius);
        if (d > EPSILON && d + EPSILON < distance)
            return (1);
        spheres = spheres->next;
    }
    return (0);
}

int plane_shadow(t_plane* planes, t_ray ray, double distance, t_shape* shape)
{
    double    d;
    t_plane* plane_next;

    while (planes)
    {
		if (shape->plane != NULL && shape->plane == planes)
        	planes = planes->next;
		if (planes == NULL)
			break;
        d = plane_ray_hit_distance(ray, planes->center, planes->orientation);
        if (d > EPSILON && d + EPSILON < distance)
        {
            return (1);
        }
        planes = planes->next;
    }
    return (0);
}

int cylinder_shadow(t_cylinder* cylinders, t_ray ray, double distance, t_shape* shape)
{
    double d;
    t_cylinder* cylinder_next;

    while (cylinders)
    {
		if (shape->cylinder != NULL && shape->cylinder == cylinders)
        	cylinders = cylinders->next;
		if (cylinders == NULL)
			break;
        d = cylinder_ray_hit_distance(ray, cylinders);
        if (d > EPSILON && d + EPSILON < distance)
        {
            return (1);
        }
        cylinders = cylinders->next;
    }
    return (0);
}

int cone_shadow(t_cone* cones, t_ray ray, double distance, t_shape* shape)
{
    double d;
    t_cone* cone_next;

    while (cones)
    {
		if (shape->cone != NULL && shape->cone == cones)
        	cones = cones->next;
		if (cones == NULL)
			break;
        d = cone_ray_hit_distance(ray, cones);
        if (d > EPSILON && d + EPSILON < distance)
        {
            return (1);
        }
        cones = cones->next;
    }
    return (0);
}

int	obj_is_shadowed(t_data* data, t_ray ray, double distance, t_shape *s)
{
	double		d;
	int		shadow;
	int		shape_shadow[3];
	t_shape*	shape;

	shape = data->shape;
	shape_shadow[0] = cone_shadow(shape->cone, ray, distance, s);
	shape_shadow[1] = sphere_shadow(shape->sphere, ray, distance, s);
	shape_shadow[2] = cylinder_shadow(shape->cylinder, ray, distance, s);
	shadow = shape_shadow[1];
    if (shadow < shape_shadow[2])
        shadow = shape_shadow[2];
	if (shadow < shape_shadow[0])
        shadow = shape_shadow[0];
	return (shadow);
}

int is_obj_shadowed(t_data* data, t_ray ray, t_hit_pt** hit_pt)
{
    int is_shadowed;
    t_vec3 lightvec;
    t_ray ray_2;
    t_light* light;
    int     sh_intensity;

    light = data->light;
    sh_intensity = 0;
    while (light)
    {
        lightvec = vec3_substract(light->position, (*hit_pt)->pt);
        update_hit_pt(hit_pt, (*hit_pt)->distance, ray, light);
        ray_2.origin = vec3_add((*hit_pt)->pt, vec3_scalar_mult((*hit_pt)->normal_vec, EPSILON));
        ray_2.direction = vec3_normalize(vec3_substract(light->position, (*hit_pt)->pt));
        if (obj_is_shadowed(data, ray_2, vec3_norm(lightvec), (*hit_pt)->shape))
            sh_intensity++;
        light = light->next;
    }
    return (sh_intensity);
}
