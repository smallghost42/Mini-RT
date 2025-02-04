/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   add_back_light_bonus.c                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: trazanad <trazanad@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/22 11:01:48 by ferafano          #+#    #+#             */
/*   Updated: 2025/02/04 10:28:57 by trazanad         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parser_bonus.h"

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
