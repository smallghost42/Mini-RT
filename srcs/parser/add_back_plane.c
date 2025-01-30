/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   add_back_plane.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ferafano <ferafano@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/15 11:27:34 by ferafano          #+#    #+#             */
/*   Updated: 2025/01/16 09:45:49 by ferafano         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parser.h"

t_plane	*lstlast_plane(t_plane *lst)
{
	if (lst)
	{
		if (lst->next)
			return (lstlast_plane(lst->next));
		else
			return (lst);
	}
	return (0);
}

void	add_back_plane(t_plane **lst, t_plane *new)
{
	if (lst)
	{
		if (*lst)
		{
			lstlast_plane(*lst)->next = new;
		}
		else
			*lst = new;
	}
}
