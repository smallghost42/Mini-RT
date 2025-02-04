/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser_utils_bonus.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: trazanad <trazanad@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/07 13:57:36 by ferafano          #+#    #+#             */
/*   Updated: 2025/02/04 14:23:38 by trazanad         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parser_bonus.h"

int	check_file_extention(char *filename)
{
	char	*str;
	char	*str2;

	if (ft_strlen(filename) < 4)
		return (1);
	str = ft_substr(filename, ft_strlen(filename) - 3, 3);
	str2 = ft_substr(filename, ft_strlen(filename) - 4, 4);
	if (ft_strcmp(str, ".rt") || !ft_strcmp(str2, "/.rt"))
	{
		free(str);
		free(str2);
		return (1);
	}
	free(str);
	free(str2);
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

int	ft_switch(t_count *count, t_data *data, int i, char **str2)
{
	if (!ft_strcmp(str2[0], "A") && i == 3 && !valid_r_amb(str2, data))
		return (count->a_l += 1, 0);
	else if (!ft_strcmp(str2[0], "C") && i == 4 && !valid_r_cam(str2, data))
		return (count->cam += 1, 0);
	else if (!ft_strcmp(str2[0], "L") && i == 4 && !valid_r_lig(str2, data))
		return (count->light += 1, 0);
	else if (!ft_strcmp(str2[0], "sp") && i == 4 && !valid_r_sph(str2, data))
		return (0);
	else if (!ft_strcmp(str2[0], "pl") && i == 4 && !valid_r_pl(str2, data))
		return (0);
	else if (!ft_strcmp(str2[0], "cy") && i == 6 && !valid_r_cyl(str2, data))
		return (0);
	else if (!ft_strcmp(str2[0], "co") && i == 6 && !valid_r_co(str2, data))
		return (0);
	else
		return (1);
}

int	check_first_and_count_param(char *str, t_count *count, t_data *data)
{
	char	**str2;
	int		i;

	i = 0;
	str2 = ft_split(str, ' ');
	if (!str2)
		return (1);
	while (str2[i] && ft_strcmp(str2[i], "\n"))
		i++;
	if (ft_switch(count, data, i, str2) != 1)
		;
	else
		return (free_split(str2), 1);
	free_split(str2);
	return (0);
}
