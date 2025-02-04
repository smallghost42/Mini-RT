/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   valid_atof_atoi_bonus.c                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: trazanad <trazanad@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/20 09:26:34 by ferafano          #+#    #+#             */
/*   Updated: 2025/02/04 10:29:11 by trazanad         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parser_bonus.h"

int	ft_valid_int(const char *str)
{
	int		i;
	long	tmp;

	i = 0;
	if (str[i] == '\0')
		return (1);
	while (str[i] != '\0')
	{
		if (i == 0 && str[1] != '\0' && (str[i] == '-' || str[i] == '+'))
			i++;
		else if ((str[i] >= 48 && str[i] <= 57) || str[i] == '\n')
			i++;
		else
			return (1);
	}
	tmp = ft_atoi(str);
	if (tmp >= -2147483648 && tmp <= 2147483647)
		return (0);
	else
		return (1);
}

int	ft_atoi(const char *nptr)
{
	int	paire;
	int	nb;

	nb = 0;
	paire = nb;
	while ((*nptr >= 9 && *nptr <= 13) || *nptr == 32)
		nptr++;
	while (*nptr == '+' || *nptr == '-')
	{
		if (*nptr == '-')
			paire++;
		nptr++;
		if (*nptr == '+' || *nptr == '-')
			return (0);
	}
	while (*nptr >= 48 && *nptr <= 57)
	{
		nb *= 10;
		nb += *nptr - 48;
		nptr++;
	}
	if (!(paire % 2))
		return (nb);
	return (-nb);
}

int	is_valid_double(char *str, int x)
{
	int	dot;
	int	after;
	int	i;

	dot = 0;
	after = 0;
	i = 0;
	x = 5;
	while (str[i] != '\0')
	{
		if (str[i] == '.')
			dot++;
		else if (i == 0 && str[1] != '\0' && (str[i] == '-' || str[i] == '+'))
			;
		else if (!isdigit(str[i]))
			return (1);
		else if (dot == 1)
			after++;
		i++;
	}
	if (dot > 1 || after > x)
		return (1);
	return (0);
}

void	var_init(t_atof *var)
{
	var->i = 0;
	var->neg = 0;
	var->result = 0;
	var->decimal_place = 0.1;
	var->is_decimal = 0;
}

double	ft_atof(const char *str)
{
	t_atof	var;

	var_init(&var);
	while (str[var.i] != '\0')
	{
		if (str[var.i] == '-' || str[var.i] == '+')
			var.neg = 1;
		else if (str[var.i] == '.')
			var.is_decimal = 1;
		else
		{
			if (!var.is_decimal)
				var.result = var.result * 10 + (str[var.i] - '0');
			else
			{
				var.result += (str[var.i] - '0') * var.decimal_place;
				var.decimal_place /= 10;
			}
		}
		var.i++;
	}
	if (var.neg)
		return (-var.result);
	return (var.result);
}
