
/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser_utils.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ferafano <ferafano@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/07 13:57:36 by ferafano          #+#    #+#             */
/*   Updated: 2025/01/20 13:00:20 by ferafano         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parser.h"

int	check_file_extention(char *filename)
{
	char	*str;

	if (ft_strlen(filename) < 4)
		return (0);
	str = ft_substr(filename, ft_strlen(filename) - 3, 3);
	if (ft_strcmp(str, ".rt"))
	{
		free(str);
		return (1);
	}
	free(str);
	return (0);
}

void	free_split(char **str)
{
	int	i;

	i = 0;
	while (str && str[i])
	{
		if (str[i])
			free(str[i]);
		i++;
	}
	free(str);
	str = NULL;
}

int	check_first_and_count_param(char *str, t_count *count, t_data *data)
{
	char	**str2;
	int		i;

	i = 0;
	str2 = ft_split(str, ' ');
	if (!str2)
		return (1);
	while (str2[i])
		i++;
	if (!ft_strcmp(str2[0], "A") && i == 3 && !valid_r_amb(str2, data))
		count->a_l += 1;
	else if (!ft_strcmp(str2[0], "C") && i == 4 && !valid_r_cam(str2, data))
		count->cam += 1;
	else if (!ft_strcmp(str2[0], "L") && i == 4 && !valid_r_lig(str2, data))
		;
	else if (!ft_strcmp(str2[0], "sp") && i == 4 && !valid_r_sph(str2, data))
		;
	else if (!ft_strcmp(str2[0], "pl") && i == 4 && !valid_r_pl(str2, data))
		;
	else if (!ft_strcmp(str2[0], "cy") && i == 6 && !valid_r_cyl(str2, data))
		;
	else if (!ft_strcmp(str2[0], "co") && i == 6 && !valid_r_co(str2, data))
		;
	else
		return (free_split(str2), 1);
	free_split(str2);
	return (0);
}
