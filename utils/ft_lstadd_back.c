/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_lstadd_back.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ael-mouz <ael-mouz@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/02/07 11:21:34 by zmrabet           #+#    #+#             */
/*   Updated: 2023/02/24 13:43:14 by ael-mouz         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

void	ft_lstadd_back(t_list **lst, t_list *new)
{
	t_list	*ls;

	if (lst)
	{
		if (*lst == NULL)
			*lst = new;
		else
		{
			ls = ft_lstlast(*lst);
			ls->next = new;
			new->prev = ls;
		}
	}
}
