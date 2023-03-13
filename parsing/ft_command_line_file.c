/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_command_line_file.c                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ael-mouz <ael-mouz@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/02/20 23:42:03 by ael-mouz          #+#    #+#             */
/*   Updated: 2023/03/13 00:40:15 by ael-mouz         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

static t_list	*ft_get_list_of_file(t_list **list)
{
	t_list	*file;

	file = NULL;
	while ((*list) && ft_strcmp((*list)->key, "<PIPE>"))
	{
		if (!ft_strcmp((*list)->key, "<FILE-OUT>") || !ft_strcmp((*list)->key,
				"<FILE-A>") || !ft_strcmp((*list)->key, "<FILE-IN>"))
			ft_add_in_list(&file, (*list)->key, (*list)->value);
		(*list) = (*list)->next;
	}
	return (file);
}

void	ft_files(t_list *tokens, t_cmd **cmd)
{
	t_list	*list;
	t_list	*files;
	t_cmd	*head;

	files = NULL;
	list = tokens;
	head = *cmd;
	files = ft_get_list_of_file(&list);
	if (files)
		(*cmd)->files = files;
	while (list)
	{
		list = list->next;
		(*cmd) = (*cmd)->next;
		(*cmd)->files = ft_get_list_of_file(&list);
	}
	(*cmd) = head;
}

void	ft_free_prompt(t_cmd **cmd, t_list **tokens, char *prompt, char *str)
{
	ft_lstclear_cmd(cmd);
	ft_lstclear(tokens);
	free(prompt);
	free(str);
}
