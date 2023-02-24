/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_join_nodes_utils.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ael-mouz <ael-mouz@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/02/17 16:24:28 by zmrabet           #+#    #+#             */
/*   Updated: 2023/02/24 13:43:14 by ael-mouz         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

void	join_double_single_with_etc(t_list **tokens, t_list *lst, int *counter)
{
	char	*trim;

	if ((!ft_strcmp(lst->key, "<DOUBLE-Q>")) && lst->next
		&& (!ft_strcmp(lst->next->key, "<COMMAND>")
			|| !ft_strcmp(lst->next->key, "<FLAG>")))
	{
		trim = ft_strtrim(lst->value, "\"");
		free(lst->value);
		lst->value = ft_strjoin(trim, lst->next->value);
		ft_remove_node(tokens, (lst->next));
		(*counter)++;
	}
	else if ((!ft_strcmp(lst->key, "<SINGLE-Q>")) && lst->next
		&& (!ft_strcmp(lst->next->key, "<COMMAND>")
			|| !ft_strcmp(lst->next->key, "<FLAG>")))
	{
		trim = ft_strtrim(lst->value, "\'");
		free(lst->value);
		lst->value = ft_strjoin(trim, lst->next->value);
		ft_remove_node(tokens, (lst->next));
		(*counter)++;
	}
}
