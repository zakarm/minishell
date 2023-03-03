/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_main_exec.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ael-mouz <ael-mouz@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/02/07 12:19:15 by zmrabet           #+#    #+#             */
/*   Updated: 2023/03/03 21:18:46 by ael-mouz         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

void	open_pipe(int fds[][2], int num_cmds)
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

void	close_pipe(int fds[][2], int num_cmds)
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

void	ft_open_file_and_dup(t_cmd *cmd, int i, int num_cmds, int fds[][2])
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

void	ft_exec_cmd(t_cmd *cmd, t_list **env, t_list **exp)
{
	pid_t	pid[ft_lstsize_cmd(cmd)];
	int		fds[ft_lstsize_cmd(cmd) - 1][2];
	int		num_cmds;
	int		i;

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
}
