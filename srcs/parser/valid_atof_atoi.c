/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   valid_atof_atoi.c                                  :+:      :+:    :+:   */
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
/*   valid_atof_atoi.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ferafano <ferafano@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/07 13:28:27 by ferafano          #+#    #+#             */
/*   Updated: 2025/01/16 10:55:09 by ferafano         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parser.h"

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

double ft_atof(const char *str)
{
	double result;
	double decimal_place;
	int is_decimal;
	int i;
	int neg;
	i = 0;
	neg = 0;
	result = 0;
	decimal_place = 0.1;
	is_decimal = 0;
	while (str[i] != '\0')
	{
		if (str[i] == '-' || str[i] == '+')
			neg = 1;
		else if (str[i] == '.')
			is_decimal = 1;
		else
		{
			if (!is_decimal)
				result = result * 10 + (str[i] - '0');
			else
			{
				result += (str[i] - '0') * decimal_place;
				decimal_place /= 10;
			}
		}
		i++;
	}
	if (neg)
		return (-result);
	return (result);
}
