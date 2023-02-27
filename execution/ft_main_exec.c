/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_main_exec.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zmrabet <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/02/07 12:19:15 by zmrabet           #+#    #+#             */
/*   Updated: 2023/02/27 17:30:31 by zmrabet          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

char	*get_value_env(t_list *env, char *key)
{
	while (env)
	{
		if (!ft_strcmp(env->key, key))
			return (env->value);
		env = env->next;
	}
	return (NULL);
}

int	open_file_and_dup(t_list **files, t_files *fd)
{
	t_list	*file;
	int		b;

	fd->fd_out = -1;
	fd->fd_in = -1;
	b = 1;
	file = *files;
	while (file)
	{
		if (!ft_strcmp(file->key, "<FILE-OUT>"))
		{
			if (fd->fd_out != -1)
				close(fd->fd_out);
			fd->fd_out = open(file->value, O_RDWR | O_CREAT | O_TRUNC, 0644);
			if (!fd->fd_out)
			{
				write(2, "minishell : ", 13);
				perror(file->value);
				b = 0;
			}
		}
		else if (!ft_strcmp(file->key, "<FILE-A>"))
		{
			if (fd->fd_out != -1)
				close(fd->fd_out);
			fd->fd_out = open(file->value, O_RDWR | O_CREAT | O_APPEND, 0644);
			if (!fd->fd_out)
			{
				write(2, "minishell : ", 13);
				perror(file->value);
				b = 0;
			}
		}
		else if (!ft_strcmp(file->key, "<FILE-IN>"))
		{
			if (!access(file->value, F_OK))
			{
				if (fd->fd_out != -1)
					close(fd->fd_in);
				fd->fd_in = open(file->value, O_RDONLY, 0644);
				if (!fd->fd_in)
				{
					write(2, "minishell : ", 13);
					perror(file->value);
					b = 0;
				}
			}
			else
			{
				write(2, "minishell : ", 13);
				perror(file->value);
				b = 0;
				break ;
			}
		}
		file = file->next;
	}
	if (b)
	{
		if (fd->fd_in != -1)
			dup2(fd->fd_in, 0);
		if (fd->fd_out != -1)
			dup2(fd->fd_out, 1);
	}
	return (b);
}

void	main_exec(char **exec_data, t_list **files, t_list **env, t_list **exp)
{
	char	**splited;
	t_files	fd;

	fd.o_fd_out = dup(1);
	fd.o_fd_in = dup(0);
	splited = NULL;
	(void)files;
	if (open_file_and_dup(files, &fd))
	{
		if (!ft_strcmp(exec_data[0], "echo"))
			echo_exec("Hello", 1);
		else if (!ft_strcmp(exec_data[0], "exit"))
			exit_exec();
		else if (!ft_strcmp(exec_data[0], "export"))
			export_exec(exec_data, env, exp);
		else if (!ft_strcmp(exec_data[0], "cd"))
			cd_exec(exec_data, env);
		else if (!ft_strcmp(exec_data[0], "pwd"))
			pwd_exec(env);
		else if (!ft_strcmp(exec_data[0], "unset"))
			unset_exec(env, exp, exec_data);
		else if (!ft_strcmp(exec_data[0], "env"))
			ft_env_exec(env);
		else
		{
			splited = ft_split(get_value_env(*env, "PATH"), ':');
			ft_execution(exec_data, env, splited, &fd);
		}
	}
}
