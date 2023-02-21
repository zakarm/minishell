/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_open_file.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ael-mouz <ael-mouz@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/02/20 23:42:03 by ael-mouz          #+#    #+#             */
/*   Updated: 2023/02/21 16:50:31 by ael-mouz         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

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

// t_list *ft_get_table_of_file(t_list **list)
// {
// 	t_list *file;
// 	int		i;

// 	file = NULL;
// 	while ((*list) && ft_strcmp((*list)->key, "<PIPE>"))
// 	{
// 		if (!ft_strcmp((*list)->key, "<FILE-OUT>") || !ft_strcmp((*list)->key,
// 				"<FILE-A>") || !ft_strcmp((*list)->key, "<FILE-IN>")
// 			|| !ft_strcmp((*list)->key, "<DELIMITER>"))
// 			ft_lstadd_back(&file,ft_lstnew(ft_strdup((*list)->key),ft_strdup((*list)->value)));
// 		(*list) = (*list)->next;
// 	}
// 	return (file);
// }

// void ft_files(t_list *tokens,t_cmd **cmd)
// {
// 	t_list *list;
// 	// t_list *temp;
// 	t_cmd *cmd1 = *cmd;
// 	int size;

// 	size = 0;
// 	cmd = NULL;
// 	list = tokens;
// 	cmd1 
// 	// temp = list;
// 	// tab = ft_get_table_of_args(&list, &temp, &size);
// 	// ft_lstadd_back_cmd(&cmd, ft_lstnew_cmd(ft_strdup("<FILES>"), tab, size));
// 	// ft_matclear(tab);
// 	while (list)
// 	{
// 		list = list->next;
// 		// temp = list;
// 		size = 0;
// 		// tab = ft_get_table_of_args(&list, &temp, &size);
// 		// ft_lstadd_back_cmd(&cmd, ft_lstnew_cmd(ft_strdup("<CMD-LINE>"), tab,
// 		// 			size));
// 		// ft_matclear(tab);
// 	}
// 	return (cmd);
// }