/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   add_back_cone_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: trazanad <trazanad@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/22 11:29:19 by ferafano          #+#    #+#             */
/*   Updated: 2025/02/04 10:28:55 by trazanad         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parser_bonus.h"

t_cone	*lstlast_cone(t_cone *lst)
{
	if (lst)
	{
		if (lst->next)
			return (lstlast_cone(lst->next));
		else
			return (lst);
	}
	return (0);
}

void	add_back_cone(t_cone **lst, t_cone *new)
{
	if (lst)
	{
		if (*lst)
		{
			lstlast_cone(*lst)->next = new;
		}
		else
			*lst = new;
	}
}
