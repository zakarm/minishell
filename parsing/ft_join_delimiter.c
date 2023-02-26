/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_join_delimiter.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zmrabet <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/02/25 13:21:30 by zmrabet           #+#    #+#             */
/*   Updated: 2023/02/26 17:53:22 by zmrabet          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

void	double_sinngle_trimmer(t_list **tokens)
{
	char	*trim;
	t_list	*lst;

	lst = *tokens;
	while (lst)
	{
		if (!ft_strcmp(lst->key, "<DOUBLE-Q>"))
		{
			trim = ft_strtrim(lst->value, "\"");
			free(lst->value);
			lst->value = trim;
		}
		else if (!ft_strcmp(lst->key, "<SINGLE-Q>"))
		{
			trim = ft_strtrim(lst->value, "\'");
			free(lst->value);
			lst->value = trim;
		}
		lst = lst->next;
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
		ft_remove_node(tokens, (lst->next));
		if (lst->next && (!ft_strcmp(lst->next->key, "<SINGLE-Q>")
				|| !ft_strcmp(lst->next->key, "<DOUBLE-Q>")))
		{
			free(lst->key);
			lst->key = ft_strdup("<DELIMITER-E>");
		}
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
			printf("%d", counter);
		}
	}
}
