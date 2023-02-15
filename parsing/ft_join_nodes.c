/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_join_nodes.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zmrabet <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/02/13 13:50:07 by zmrabet           #+#    #+#             */
/*   Updated: 2023/02/15 12:49:57 by zmrabet          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

void	ft_join_nodes(t_list **tokens)
{
	t_list *lst;

	lst = *tokens;
	while (lst)
	{
		if (!ft_strcmp(lst->key, "<COMMAND>") &&
			lst->next &&
			!ft_strcmp(lst->next->key, "<COMMAND>"))
		{
			lst->value = ft_strjoin(lst->value, lst->next->value);
			ft_remove_node(tokens, (lst->next));
		}
		if (!ft_strcmp(lst->key, "<COMMAND>") &&
			lst->next &&
			!ft_strcmp(lst->next->key, "<FLAG>"))
		{
			lst->value = ft_strjoin(lst->value, lst->next->value);
			ft_remove_node(tokens, (lst->next));
		}
		lst = lst->next;
	}
}