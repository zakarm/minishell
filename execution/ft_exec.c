/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_exec.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zmrabet <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/03/01 12:12:13 by ael-mouz          #+#    #+#             */
/*   Updated: 2023/03/02 17:09:21 by zmrabet          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

char	*ft_get_cmd_path(t_list *env, char *cmd)
{
	char	**paths;
	char	*join;
	int		i;
	int		err;

	i = 0;
	err = 0;
	paths = NULL;
	paths = ft_split(get_value_env(env, "PATH"), ':');
	while (paths && paths[i] && !err)
	{
		join = NULL;
		join = ft_strjoin(ft_strdup(paths[i]), "/");
		join = ft_strjoin(join, cmd);
		if (!access(join, F_OK) && !access(join, X_OK))
			err = 1;
		else
			free(join);
		i++;
	}
	ft_matclear(paths);
	if (err)
		return (join);
	else
		return (NULL);
}

void	ft_exec_cmd_(t_cmd *cmd, t_list *env, int *fd)
{
	char	*cmdl;
	char	**mat_env;
	pid_t	pid;

	if (!access(cmd->value[0], F_OK) && !access(cmd->value[0], X_OK))
	{
		pid = fork();
		if (pid < 0)
			return ;
		else if (pid == 0)
		{
			close(fd[0]);
			dup2(fd[1], 1);
			mat_env = from_lst_to_matrix(env);
			execve(cmd->value[0], cmd->value, mat_env);
			ft_matclear(mat_env);
		}
		else
			wait(NULL);
	}
	else
	{
		cmdl = ft_get_cmd_path(env, cmd->value[0]);
		if (!cmdl)
			printf("minishell : %s: command not found\n",
					cmd->value[0]);
		else
		{
			pid = fork();
			if (pid < 0)
				return ;
			else if (pid == 0)
			{
				close(fd[0]);
				dup2(fd[1], 1);
				mat_env = from_lst_to_matrix(env);
				execve(cmdl, cmd->value, mat_env);
				ft_matclear(mat_env);
				free(cmdl);
			}
			else
				wait(NULL);
		}
	}
}

void	command(t_cmd *cmd, t_list **env, t_list **exp, int *fd)
{
	if (!ft_strcmp(cmd->value[0], "echo"))
		echo_exec(cmd->value);
	else if (!ft_strcmp(cmd->value[0], "exit"))
		exit_exec();
	else if (!ft_strcmp(cmd->value[0], "export"))
		export_exec(cmd->value, env, exp);
	else if (!ft_strcmp(cmd->value[0], "cd"))
		cd_exec(cmd->value, env);
	else if (!ft_strcmp(cmd->value[0], "pwd"))
		pwd_exec(env);
	else if (!ft_strcmp(cmd->value[0], "unset"))
		ft_unset_exec(cmd->value, env, exp);
	else if (!ft_strcmp(cmd->value[0], "env"))
		ft_env_exec(env);
	else if (!opendir(cmd->value[0]))
		ft_exec_cmd_(cmd, *env, fd);
	else
		printf("minishell : %s:is a directory\n", cmd->value[0]);
}

void	ft_exec_cmd(t_cmd *cmd, t_list **env, t_list **exp)
{
	int	len;
	int	fd[2];
	int	fd_in;
	int	i;

	i = 0;
	fd_in = dup(0);
	len = ft_lstsize_cmd(cmd) - 1;
	if (len == 0)
	{
		command(cmd, env, exp, fd);
		wait(NULL);
	}
	else
	{
		while (i++ < len)
		{
			pipe(fd);
			command(cmd, env, exp, fd);
			close(fd[1]);
			dup2(fd[0], 0);
			close(fd[0]);
			cmd = cmd->next;
		}
		command(cmd, env, exp, fd);
		wait(NULL);
		close(fd[0]);
		dup2(fd_in, 0);
		close(fd_in);
	}
}

// t_files	fdl;
// fdl.fd_in = 0;
// fdl.fd_out = 1;
// (void)env;
// (void)exp;
// if (!open_file_and_dup(cmd->files, &fdl))
// 	return ;