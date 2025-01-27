/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   range_check_elem.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: trazanad <trazanad@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/20 09:26:34 by ferafano          #+#    #+#             */
/*   Updated: 2025/01/27 12:51:34 by trazanad         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   range_check_elem.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ferafano <ferafano@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/10 07:25:29 by ferafano          #+#    #+#             */
/*   Updated: 2025/01/16 10:47:54 by ferafano         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parser.h"

int	valid_r_sph(char **str2, t_data *data)
{
	t_sphere	*sphere;

	sphere = malloc(sizeof(t_sphere));
	if (!sphere)
		return (1);
	if (check_valid_coordinate(str2[1], &sphere->center))
		return (free(sphere), 1);
	if (is_valid_double(str2[2], 2))
		return (free(sphere), 1);
	sphere->radius = ft_atof(str2[2]) * 0.5;
	if (check_valid_rgb(str2[3], &sphere->color))
		return (free(sphere), 1);
	sphere->next = NULL;
	if (data->shape->sphere)
		add_back_sphere(&(data->shape->sphere), sphere);
	else
		data->shape->sphere = sphere;
	return (0);
}

int	valid_r_pl(char **str2, t_data *data)
{
	t_plane	*plane;

	plane = malloc(sizeof(t_plane));
	if (!plane)
		return (1);
	if (check_valid_coordinate(str2[1], &plane->center))
		return (free(plane), 1);
	if (check_3dnormaliser(str2[2], &plane->orientation))
		return (free(plane), 1);
	if (check_valid_rgb(str2[3], &plane->color))
		return (free(plane), 1);
	plane->next = NULL;
	if (data->shape->plane)
		add_back_plane(&(data->shape->plane), plane);
	else
		data->shape->plane = plane;
	return (0);
}

int	valid_r_cyl(char **str2, t_data *data)
{
	t_cylinder	*cylinder;

	cylinder = malloc(sizeof(t_cylinder));
	if (!cylinder)
		return (1);
	if (check_valid_coordinate(str2[1], &cylinder->center))
		return (free(cylinder), 1);
	if (check_3dnormaliser(str2[2], &cylinder->orientation))
		return (free(cylinder), 1);
	if (is_valid_double(str2[3], 2))
		return (free(cylinder), 1);
	cylinder->radius = ft_atof(str2[3]) * 0.5;
	if (is_valid_double(str2[4], 2))
		return (free(cylinder), 1);
	cylinder->height = ft_atof(str2[4]);
	if (check_valid_rgb(str2[5], &cylinder->color))
		return (free(cylinder), 1);
	cylinder->next = NULL;
	if (data->shape->cylinder)
		add_back_cylinder(&(data->shape->cylinder), cylinder);
	else
		data->shape->cylinder = cylinder;
	return (0);
}

int	valid_r_co(char **str2, t_data *data)
{
	t_cone	*cone;

	cone = malloc(sizeof(t_cone));
	if (!cone)
		return (1);
	if (check_valid_coordinate(str2[1], &cone->vertex))
		return (free(cone), 1);
	if (check_3dnormaliser(str2[2], &cone->axis))
		return (free(cone), 1);
	if (is_valid_double(str2[3], 2))
		return (free(cone), 1);
	cone->height = ft_atof(str2[3]);
	if (ft_valid_int(str2[4]))
		return (free(cone), 1);
	cone->angle = ft_atoi(str2[4]);
	if (cone->angle <= 0 || cone->angle >= 90)
		return (free(cone), 1);
	if (check_valid_rgb(str2[5], &cone->color))
		return (free(cone), 1);
	cone->next = NULL;
	if (data->shape->cone)
		add_back_cone(&(data->shape->cone), cone);
	else
		data->shape->cone = cone;
	return (0);
}
