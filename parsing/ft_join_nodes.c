/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_join_nodes.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ael-mouz <ael-mouz@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/02/13 13:50:07 by zmrabet           #+#    #+#             */
/*   Updated: 2023/02/14 20:39:49 by ael-mouz         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

// void	ft_join_nodes(t_list **tokens)
// {
// 	t_list	*lst;
// 	t_list	*temp;

// 	lst = *tokens;
// 	temp = NULL;
// 	while (lst)
// 	{
// 		// if (!ft_strcmp(lst->key, "<SPACE>"))
// 		// {
// 		// 	if ((lst->next && lst->prev &&
// 		// 	!ft_strcmp(lst->next->key, "<COMMAND>") &&
// 		// 	!ft_strcmp(lst->prev->key, "<COMMAND>")))
// 		// 		ft_remove_node(tokens, temp, lst);
// 		// }
// 		if (!ft_strcmp(lst->key, "<COMMAND>"))

// 		lst = lst->next;
// 	}
// }