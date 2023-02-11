/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_lstclear.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zmrabet <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/02/08 14:31:35 by zmrabet           #+#    #+#             */
/*   Updated: 2023/02/11 13:49:18 by zmrabet          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

void	ft_lstclear(t_list **lst)
{
	t_list	*swap;

	if (lst)
	{
		if (*lst)
		{
			while (*lst)
			{
				swap = (*lst)->next;
				// if (swap->prev)
                //     swap->prev->next = swap->next;
                // if (swap->next)
                //     swap->next->prev = swap->prev;
                free((*lst)->key);
                free((*lst)->value);
				free(*lst);
				*lst = swap;
			}
		}
	}
	(*lst) = NULL;
}
