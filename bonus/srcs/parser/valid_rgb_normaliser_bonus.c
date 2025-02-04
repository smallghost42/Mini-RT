/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   valid_rgb_normaliser_bonus.c                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: trazanad <trazanad@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/07 14:46:25 by ferafano          #+#    #+#             */
/*   Updated: 2025/02/04 10:29:13 by trazanad         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parser_bonus.h"

int	nb_virgule(char *color)
{
	int	i;
	int	n;

	i = 0;
	n = 0;
	while (color && color[i])
	{
		if (color[i] == ',')
			n++;
		i++;
	}
	return (n);
}

int	count(char **cord2)
{
	int	i;

	i = 0;
	while (cord2 && cord2[i])
	{
		if (cord2[i][0] == '\0' || cord2[i][0] == '\n')
			return (-1);
		i++;
	}
	return (i);
}

int	check_valid_rgb(char *color, t_color *col)
{
	char	**rgb;
	int		i;

	i = 0;
	rgb = ft_split(color, ',');
	if (!rgb || count(rgb) != 3 || nb_virgule(color) != 2)
		return (free_split(rgb), 1);
	while (rgb[i])
	{
		if (ft_valid_int(rgb[i]) || ft_atoi(rgb[i]) < 0
			|| ft_atoi(rgb[i]) > 255)
			return (free_split(rgb), 1);
		col->r = ft_atoi(rgb[0]);
		col->g = ft_atoi(rgb[1]);
		col->b = ft_atoi(rgb[2]);
		col->t = 1;
		i++;
	}
	if (i != 3)
	{
		free_split(rgb);
		return (1);
	}
	free_split(rgb);
	return (0);
}

int	check_valid_coordinate(char *cord, t_vec3 *vec3)
{
	char	**cord2;
	int		i;

	i = 0;
	cord2 = ft_split(cord, ',');
	if (!cord2 || count(cord2) != 3 || nb_virgule(cord) != 2)
		return (free_split(cord2), 1);
	while (cord2[i])
	{
		if (is_valid_double(cord2[i], 1))
			return (free_split(cord2), 1);
		vec3->x = ft_atof(cord2[0]);
		vec3->y = ft_atof(cord2[1]);
		vec3->z = ft_atof(cord2[2]);
		i++;
	}
	if (i != 3)
	{
		free_split(cord2);
		return (1);
	}
	free_split(cord2);
	return (0);
}

int	check_3dnormaliser(char *cord, t_vec3 *vec3)
{
	char	**coord;
	int		i;

	i = 0;
	coord = ft_split(cord, ',');
	if (!cord || count(coord) != 3 || nb_virgule(cord) != 2)
		return (free_split(coord), 1);
	while (coord[i])
	{
		if (is_valid_double(coord[i], 1) || ft_atof(coord[i]) < -1.0
			|| ft_atof(coord[i]) > 1.0)
			return (free_split(coord), 1);
		vec3->x = ft_atof(coord[0]);
		vec3->y = ft_atof(coord[1]);
		vec3->z = ft_atof(coord[2]);
		i++;
	}
	if (i != 3 || normalize_vector(vec3) == 1)
	{
		free_split(coord);
		return (1);
	}
	free_split(coord);
	return (0);
}
