/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_command_line_file.c                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zmrabet <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/02/20 23:42:03 by ael-mouz          #+#    #+#             */
/*   Updated: 2023/03/09 14:26:51 by zmrabet          ###   ########.fr       */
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

// void	ft_error_printer(int o, char *cmd, int o2)
// {
// 	write(2, "minishell :", 12);
// 	if (o == 1)
// 		write(2, cmd, 12);
// 	if (o == 3)
// 		write(2, "error retrieving current directory:
// getcwd: cannot access parent directories:
// No such file or directory\n", 104);
// 	if (o == 1 && o2 == 2)
// 		write(2, ": HOME not set\n", 16);
// 	if (o == 1 && o2 == 3)
// 		write(2, ": OLDPWD not set\n", 18);
// 	if (o == 1 && o2 == 4)
// 		write(2, ": command not found\n", 21);
// 	if (o == 1 && o2 == 5)
// 		write(2, ": is a directory\n", 18);
// 	if (o == 1 && o2 == 6)
// 		write(2, ": not a valid identifier\n", 26);
// }