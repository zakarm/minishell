/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_join_delimiter.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zmrabet <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/02/25 13:21:30 by zmrabet           #+#    #+#             */
/*   Updated: 2023/02/28 16:12:45 by zmrabet          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

void	ft_trim_double_and_single(t_list **tokens)
{
	t_list	*list;
	char	*trim;

	list = *tokens;
	while (list)
	{
		if (!ft_strcmp(list->key, "<DOUBLE-Q>"))
		{
			trim = ft_strtrim(list->value, "\"");
			free(list->value);
			list->value = ft_strdup(trim);
			free(trim);
		}
		else if (!ft_strcmp(list->key, "<SINGLE-Q>"))
		{
			trim = ft_strtrim(list->value, "\'");
			free(list->value);
			list->value = ft_strdup(trim);
			free(trim);
		}
		list = list->next;
	}
}

static void	ft_joiner_command_flag_double_single(t_list **tokens, t_list *lst,
		int *counter)
{
	char	*data;

	data = NULL;
	if ((!ft_strcmp(lst->key, "<DELIMITER>") || !ft_strcmp(lst->key,
				"<DELIMITER-E>")) && lst->next && (!ft_strcmp(lst->next->key,
				"<COMMAND>") || !ft_strcmp(lst->next->key, "<FLAG>")
			|| !ft_strcmp(lst->next->key, "<SINGLE-Q>")
			|| !ft_strcmp(lst->next->key, "<DOUBLE-Q>")
			|| !ft_strcmp(lst->next->key, "<VARIABLE>")))
	{
		lst->value = ft_strjoin(lst->value, lst->next->value);
		if (lst->next && (!ft_strcmp(lst->next->key, "<SINGLE-Q>")
				|| !ft_strcmp(lst->next->key, "<DOUBLE-Q>")))
		{
			free(lst->key);
			lst->key = ft_strdup("<DELIMITER-E>");
		}
		ft_remove_node(tokens, (lst->next));
		(*counter)++;
	}
}

void	ft_join_delimiter(t_list **tokens)
{
	t_list	*lst;
	int		counter;

	counter = 1;
	while (counter)
	{
		counter = 0;
		lst = *tokens;
		while (lst)
		{
			ft_joiner_command_flag_double_single(tokens, lst, &counter);
			lst = lst->next;
		}
	}
}
