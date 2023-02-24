/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_join_nodes.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ael-mouz <ael-mouz@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/02/13 13:50:07 by zmrabet           #+#    #+#             */
/*   Updated: 2023/02/24 13:43:14 by ael-mouz         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

static void	join_single_with_double(t_list **tokens, t_list *lst, int *counter)
{
	char	*trim;
	char	*trim2;

	if ((!ft_strcmp(lst->key, "<DOUBLE-Q>")) && lst->next
		&& !ft_strcmp(lst->next->key, "<SINGLE-Q>"))
	{
		trim = ft_strtrim(lst->next->value, "\'");
		trim2 = ft_strtrim(lst->value, "\"");
		free(lst->value);
		lst->value = ft_strjoin(trim2, trim);
		free(trim);
		ft_remove_node(tokens, (lst->next));
		(*counter)++;
	}
	else if ((!ft_strcmp(lst->key, "<SINGLE-Q>")) && lst->next
		&& !ft_strcmp(lst->next->key, "<DOUBLE-Q>"))
	{
		trim = ft_strtrim(lst->next->value, "\"");
		trim2 = ft_strtrim(lst->value, "\'");
		free(lst->value);
		lst->value = ft_strjoin(trim2, trim);
		free(trim);
		ft_remove_node(tokens, (lst->next));
		(*counter)++;
	}
}

static void	join_doubles_or_singles(t_list **tokens, t_list *lst, int *counter)
{
	char	*trim;
	char	*trim2;

	if ((!ft_strcmp(lst->key, "<DOUBLE-Q>")) && lst->next
		&& !ft_strcmp(lst->next->key, "<DOUBLE-Q>"))
	{
		trim = ft_strtrim(lst->next->value, "\"");
		trim2 = ft_strtrim(lst->value, "\"");
		free(lst->value);
		lst->value = ft_strjoin(trim2, trim);
		free(trim);
		ft_remove_node(tokens, (lst->next));
		(*counter)++;
	}
	else if ((!ft_strcmp(lst->key, "<SINGLE-Q>")) && lst->next
		&& !ft_strcmp(lst->next->key, "<SINGLE-Q>"))
	{
		trim = ft_strtrim(lst->next->value, "\'");
		trim2 = ft_strtrim(lst->value, "\'");
		free(lst->value);
		lst->value = ft_strjoin(trim2, trim);
		free(trim);
		ft_remove_node(tokens, (lst->next));
		(*counter)++;
	}
}

static void	join_double_single_flag_command(t_list **tokens, t_list *lst,
		int *counter)
{
	char	*trim;

	if ((!ft_strcmp(lst->key, "<COMMAND>") || !ft_strcmp(lst->key, "<FLAG>"))
		&& lst->next && !ft_strcmp(lst->next->key, "<DOUBLE-Q>"))
	{
		trim = ft_strtrim(lst->next->value, "\"");
		lst->value = ft_strjoin(lst->value, trim);
		free(trim);
		ft_remove_node(tokens, (lst->next));
		(*counter)++;
	}
	else if ((!ft_strcmp(lst->key, "<COMMAND>") || !ft_strcmp(lst->key,
				"<FLAG>")) && lst->next && !ft_strcmp(lst->next->key,
			"<SINGLE-Q>"))
	{
		trim = ft_strtrim(lst->next->value, "\'");
		lst->value = ft_strjoin(lst->value, trim);
		free(trim);
		ft_remove_node(tokens, (lst->next));
		(*counter)++;
	}
}

static void	join_command_with_command_or_flag(t_list **tokens, t_list *lst,
		int *counter)
{
	if ((!ft_strcmp(lst->key, "<COMMAND>") || !ft_strcmp(lst->key, "<FLAG>"))
		&& lst->next && !ft_strcmp(lst->next->key, "<COMMAND>"))
	{
		lst->value = ft_strjoin(lst->value, lst->next->value);
		ft_remove_node(tokens, (lst->next));
		(*counter)++;
	}
	else if (!ft_strcmp(lst->key, "<COMMAND>") && lst->next
		&& !ft_strcmp(lst->next->key, "<FLAG>"))
	{
		lst->value = ft_strjoin(lst->value, lst->next->value);
		ft_remove_node(tokens, (lst->next));
		(*counter)++;
	}
}

void	ft_join_nodes(t_list **tokens)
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
			join_double_single_flag_command(tokens, lst, &counter);
			join_command_with_command_or_flag(tokens, lst, &counter);
			join_doubles_or_singles(tokens, lst, &counter);
			join_single_with_double(tokens, lst, &counter);
			join_double_single_with_etc(tokens, lst, &counter);
			lst = lst->next;
		}
	}
}
