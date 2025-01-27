/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   add_back_cone.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ferafano <ferafano@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/22 11:29:19 by ferafano          #+#    #+#             */
/*   Updated: 2025/01/22 11:31:09 by ferafano         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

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

t_cone *lstlast_cone (t_cone *lst)
{
	if (lst)
	{
		if (lst->next)
			return (lstlast_cone (lst->next));
		else
			return (lst);
	}
	return (0);
}

void	add_back_cone (t_cone **lst, t_cone *new)
{
	if (lst)
	{
		if (*lst)
		{
			lstlast_cone (*lst)->next = new;
		}
		else
			*lst = new;
	}
}
