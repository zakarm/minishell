/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_clear.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zmrabet <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/02/08 14:31:35 by zmrabet           #+#    #+#             */
/*   Updated: 2023/02/08 14:33:47 by zmrabet          ###   ########.fr       */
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
                free((*lst)->key);
                free((*lst)->value);
				free(*lst);
				*lst = swap;
			}
		}
	}
	(*lst) = NULL;
}
