/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_command_line.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ael-mouz <ael-mouz@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/02/17 14:56:51 by ael-mouz          #+#    #+#             */
/*   Updated: 2023/02/17 23:15:36 by ael-mouz         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

void	ft_open_file(t_list *tokens, char *key, int flag)
{
	t_list	*list;
	int		fd;

	list = tokens;
	while (list)
	{
		if (!ft_strcmp(list->key, key))
		{
			fd = open(list->value, O_RDWR | O_CREAT | flag, 0644);
			if (!fd)
				return ;
			ft_putchar_fd(O_APPEND, fd);
		}
		list = list->next;
	}
}
