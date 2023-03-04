/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_main_exec.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zmrabet <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/02/07 12:19:15 by zmrabet           #+#    #+#             */
/*   Updated: 2023/03/04 14:39:12 by zmrabet          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

void	open_pipe(int **fds, int num_cmds)
{
	int	i;

	i = 0;
	while (i < num_cmds - 1)
	{
		if (pipe(fds[i++]) == -1)
		{
			perror("minishell: pipe");
			exit(1);
		}
	}
}

void	close_pipe(int **fds, int num_cmds)
{
	int	j;

	j = 0;
	while (j < num_cmds - 1)
	{
		close(fds[j][0]);
		close(fds[j][1]);
		j++;
	}
}

void	ft_open_file_and_dup(t_cmd *cmd, int i, int num_cmds, int **fds)
{
	t_files	fdl;

	fdl.fd_in = -1;
	fdl.fd_out = -1;
	if (!open_file_redirection(cmd->files, &fdl))
		exit(1);
	if (fdl.fd_in != -1)
		dup2(fdl.fd_in, 0);
	else if (i > 0)
		dup2(fds[i - 1][0], 0);
	if (fdl.fd_out != -1)
		dup2(fdl.fd_out, 1);
	else if (i < num_cmds - 1)
		dup2(fds[i][1], 1);
}

int	isbuiltin(t_cmd	*cmd)
{
	if (!ft_strcmp(cmd->value[0], "echo") || !ft_strcmp(cmd->value[0], "exit")
		|| !ft_strcmp(cmd->value[0], "export") || !ft_strcmp(cmd->value[0],
			"cd") || !ft_strcmp(cmd->value[0], "pwd")
		|| !ft_strcmp(cmd->value[0], "unset") || !ft_strcmp(cmd->value[0],
			"env"))
		return (1);
	return (0);
}


void	ft_exec_cmd(t_cmd *cmd, t_list **env, t_list **exp)
{
	pid_t	*pid;
	int		**fds;
	int		num_cmds;
	int		i;

	if (isbuiltin(cmd) && ft_lstsize_cmd(cmd) == 1)
	{
		//redir
		command_built(cmd, env, exp);
		return ;
	}
	pid = (pid_t *)malloc(ft_lstsize_cmd(cmd) * sizeof(pid_t));
	if (!pid)
		return ;
	fds = (int **)malloc((ft_lstsize_cmd(cmd) - 1) * sizeof(int *));
	if (!fds)
		return ;
	i = -1;
	while (++i < ft_lstsize_cmd(cmd) - 1)
	{
		fds[i] = malloc(2 * sizeof(int));
		if (!fds[i])
			return ;
	}
	num_cmds = ft_lstsize_cmd(cmd);
	open_pipe(fds, num_cmds);
	i = 0;
	while (cmd)
	{
		pid[i] = fork();
		if (pid[i] == 0)
		{
			ft_open_file_and_dup(cmd, i, num_cmds, fds);
			close_pipe(fds, num_cmds);
			command_type(cmd, env, exp);
			ft_free_fds(fds, cmd);
		}
		else if (pid[i] == -1)
		{
			perror("minishell: fork");
			exit(1);
		}
		cmd = cmd->next;
		i++;
	}
	close_pipe(fds, num_cmds);
	i = 0;
	while (i < num_cmds)
		waitpid(pid[i++], NULL, 0);
	ft_free_fds(fds, cmd);
	free(pid);
}
