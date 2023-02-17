/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_join_nodes.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ael-mouz <ael-mouz@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/02/13 13:50:07 by zmrabet           #+#    #+#             */
/*   Updated: 2023/02/17 13:02:56 by ael-mouz         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

void	ft_join_nodes(t_list **tokens)
{
	t_list	*lst;
	int		i;

	i = 1;
	while (i)
	{
		i = 0;
		lst = *tokens;
		while (lst)
		{
			if (!ft_strcmp(lst->key, "<COMMAND>") && lst->next
				&& !ft_strcmp(lst->next->key, "<COMMAND>"))
			{
				lst->value = ft_strjoin(lst->value, lst->next->value);
				ft_remove_node(tokens, (lst->next));
				i++;
			}
			if (!ft_strcmp(lst->key, "<COMMAND>") && lst->next
				&& !ft_strcmp(lst->next->key, "<FLAG>"))
			{
				lst->value = ft_strjoin(lst->value, lst->next->value);
				ft_remove_node(tokens, (lst->next));
				i++;
			}
			if ((!ft_strcmp(lst->key, "<COMMAND>") || !ft_strcmp(lst->key,
						"<FLAG>")) && lst->next && !ft_strcmp(lst->next->key,
					"<DOUBLE-Q>"))
			{
				lst->value = ft_strjoin(lst->value, ft_strtrim(lst->next->value,
							"\""));
				ft_remove_node(tokens, (lst->next));
				i++;
			}
			if ((!ft_strcmp(lst->key, "<DOUBLE-Q>")) && lst->next
				&& !ft_strcmp(lst->next->key, "<DOUBLE-Q>"))
			{
				lst->value = ft_strjoin(ft_strtrim(lst->value, "\""),
							ft_strtrim(lst->next->value, "\""));
				ft_remove_node(tokens, (lst->next));
				i++;
			}
			if ((!ft_strcmp(lst->key, "<COMMAND>") || !ft_strcmp(lst->key,
						"<FLAG>")) && lst->next && !ft_strcmp(lst->next->key,
					"<SINGLE-Q>"))
			{
				lst->value = ft_strjoin(lst->value, ft_strtrim(lst->next->value,
							"\'"));
				ft_remove_node(tokens, (lst->next));
				i++;
			}
			if ((!ft_strcmp(lst->key, "<SINGLE-Q>")) && lst->next
				&& !ft_strcmp(lst->next->key, "<SINGLE-Q>"))
			{
				lst->value = ft_strjoin(ft_strtrim(lst->value, "\'"),
							ft_strtrim(lst->next->value, "\'"));
				ft_remove_node(tokens, (lst->next));
				i++;
			}
			if ((!ft_strcmp(lst->key, "<SINGLE-Q>")) && lst->next
				&& !ft_strcmp(lst->next->key, "<DOUBLE-Q>"))
			{
				lst->value = ft_strjoin(ft_strtrim(lst->value, "\'"),
							ft_strtrim(lst->next->value, "\""));
				ft_remove_node(tokens, (lst->next));
				i++;
			}
			if ((!ft_strcmp(lst->key, "<DOUBLE-Q>")) && lst->next
				&& !ft_strcmp(lst->next->key, "<SINGLE-Q>"))
			{
				lst->value = ft_strjoin(ft_strtrim(lst->value, "\""),
							ft_strtrim(lst->next->value, "\'"));
				ft_remove_node(tokens, (lst->next));
				i++;
			}
			lst = lst->next;
		}
	}
}
