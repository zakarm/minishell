/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_open_files_exc.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ael-mouz <ael-mouz@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/02/28 20:36:00 by ael-mouz          #+#    #+#             */
/*   Updated: 2023/03/01 12:24:13 by ael-mouz         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

void	open_file_out_append(char *file, int flag, int *fd_out, int *err)
{
	close(*fd_out);
	*fd_out = -1;
	if (flag == 1)
		*fd_out = open(file, O_RDWR | O_CREAT | O_TRUNC, 0644);
	else if (flag == 2)
		*fd_out = open(file, O_RDWR | O_CREAT | O_APPEND, 0644);
	if (!*fd_out || access(file, F_OK) || access(file, W_OK))
	{
		*err *= 0;
		write(2, "minishell : ", 13);
		perror(file);
	}
}

void	open_file_in(char *file, int *fd_in, int *err)
{
	close(*fd_in);
	*fd_in = -1;
	*fd_in = open(file, O_RDONLY, 0644);
	if (!*fd_in || access(file, F_OK) || access(file, R_OK))
	{
		*err *= 0;
		write(2, "minishell : ", 13);
		perror(file);
	}
}

int	open_file_and_dup(t_list *files,t_files	*fd)
{
	t_list	*file;
	// t_files	fd;
	int		err;

	file = files;
	// fd.fd_out = -1;
	// fd.fd_in = -1;
	err = 1;
	while (file)
	{
		if (err == 1)
		{
			if (!ft_strcmp(file->key, "<FILE-OUT>"))
				open_file_out_append(file->value, 1, &fd->fd_out, &err);
			else if (!ft_strcmp(file->key, "<FILE-A>"))
				open_file_out_append(file->value, 2, &fd->fd_out, &err);
			else if (!ft_strcmp(file->key, "<FILE-IN>"))
				open_file_in(file->value, &fd->fd_in, &err);
		}
		file = file->next;
	}
	return (err);
}
