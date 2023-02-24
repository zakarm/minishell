/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_heredoc.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ael-mouz <ael-mouz@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/02/14 12:20:35 by zmrabet           #+#    #+#             */
/*   Updated: 2023/02/24 13:43:14 by ael-mouz         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

void	ft_heredoc(char *delimiter)
{
	char	*str;
	int		fd;

	fd = open("file7878745.txt", O_RDWR | O_CREAT, 0777);
	if (fd == -1)
		return ;
	while (1)
	{
		str = readline("heredoc> ");
		if (!str)
			return ;
		if (!ft_strcmp(delimiter, str))
			return ;
		ft_putendl_fd(str, fd);
		free(str);
	}
}
