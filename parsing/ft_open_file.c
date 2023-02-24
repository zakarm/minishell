/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_open_file.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ael-mouz <ael-mouz@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/02/20 23:42:03 by ael-mouz          #+#    #+#             */
/*   Updated: 2023/02/24 13:43:14 by ael-mouz         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

t_list	*ft_get_list_of_file(t_list **list)
{
	t_list	*file;

	file = NULL;
	while ((*list) && ft_strcmp((*list)->key, "<PIPE>"))
	{
		if (!ft_strcmp((*list)->key, "<FILE-OUT>") || !ft_strcmp((*list)->key,
				"<FILE-A>") || !ft_strcmp((*list)->key, "<FILE-IN>")
			|| !ft_strcmp((*list)->key, "<DELIMITER>"))
			ft_lstadd_back(&file, ft_lstnew(ft_strdup((*list)->key),
					ft_strdup((*list)->value)));
		(*list) = (*list)->next;
	}
	return (file);
}

void	ft_files(t_list *tokens, t_cmd **cmd)
{
	t_list	*list;
	t_cmd	*head;

	list = tokens;
	head = *cmd;
	(*cmd)->files = ft_get_list_of_file(&list);
	while (list)
	{
		list = list->next;
		(*cmd) = (*cmd)->next;
		(*cmd)->files = ft_get_list_of_file(&list);
	}
	(*cmd) = head;
}

// void	ft_open_file(t_list **list, t_cmd *cmd)
// {
// 	int	fd_in;
// 	int	fd_out;
// 	int	b;
// 	b = 1;
// 	while ((*list) && ft_strcmp((*list)->key, "<PIPE>"))
// 	{
// 		if (b)
// 		{
// 			if (!ft_strcmp((*list)->key, "<FILE-OUT>"))
// 			{
// 				close(fd_out);
// 				fd_out = open((*list)->value, O_RDWR | O_CREAT | O_TRUNC, 0644);
// 				if (!fd_out)
// 					return ;
// 			}
// 			else if (!ft_strcmp((*list)->key, "<FILE-A>"))
// 			{
// 				close(fd_out);
// 				fd_out = open((*list)->value, O_RDWR | O_CREAT | O_APPEND,
// 						0644);
// 				if (!fd_out)
// 					return ;
// 			}
// 			else if (!ft_strcmp((*list)->key, "<FILE-IN>"))
// 			{
// 				if (access((*list)->value, R_OK))
// 				{
// 					close(fd_out);
// 					fd_in = open((*list)->value, O_RDONLY, 0644);
// 					if (!fd_in)
// 						return ;
// 				}
// 				else
// 					b = 0;
// 			}
// 			else if (!ft_strcmp((*list)->key, "<DELIMITER>"))
// 			{
// 				fd_in = open("file455", O_RDONLY, 0644);
// 				if (!fd_in)
// 					return ;
// 			}
// 		}
// 		(*list) = (*list)->next;
// 	}
// }