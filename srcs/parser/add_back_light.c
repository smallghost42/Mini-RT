/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   add_back_light.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ferafano <ferafano@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/22 11:01:48 by ferafano          #+#    #+#             */
/*   Updated: 2025/01/22 11:07:32 by ferafano         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parser.h"

t_light	*lstlast_light(t_light *lst)
{
	if (lst)
	{
		if (lst->next)
			return (lstlast_light(lst->next));
		else
			return (lst);
	}
	return (0);
}

void	add_back_light(t_light **lst, t_light *new)
{
	if (lst)
	{
		if (*lst)
		{
			lstlast_light(*lst)->next = new;
		}
		else
			*lst = new;
	}
}
