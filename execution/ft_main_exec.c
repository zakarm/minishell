/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_main_exec.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ael-mouz <ael-mouz@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/02/07 12:19:15 by zmrabet           #+#    #+#             */
/*   Updated: 2023/03/09 17:44:51 by ael-mouz         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

static void	ft_open_file_and_dup(t_cmd *cmd, int i, int num_cmds, int **fds)
{
	t_files	fdl;

	fdl.fd_in = -1;
	fdl.fd_out = -1;
	if (!open_file_redirection(cmd->files, &fdl))
		exit(g_exit_status);
	if (fdl.fd_in != -1 && fdl.fd_in != 0)
		dup2(fdl.fd_in, 0);
	else if (i > 0)
		dup2(fds[i - 1][0], 0);
	if (fdl.fd_out != -1 && fdl.fd_in != 1)
		dup2(fdl.fd_out, 1);
	else if (i < num_cmds - 1)
		dup2(fds[i][1], 1);
}

static void	ft_run_cmd(t_info *info, t_cmd *cmd, t_list **env, t_list **exp)
{
	signal(SIGINT, SIG_DFL);
	signal(SIGQUIT, SIG_DFL);
	ft_open_file_and_dup(cmd, info->i, info->num_cmds, info->fds);
	close_pipe(info->fds, info->num_cmds);
	if (cmd->value && *cmd->value[0])
		command_type(cmd, env, exp);
	else
		exit(0);
}

void	ft_fork_command(t_info *info, t_cmd *cmd, t_list **env, t_list **exp)
{
	int	i;

	i = 0;
	signal(SIGINT, SIG_IGN);
	open_pipe(info->fds, info->num_cmds);
	while (cmd)
	{
		info->pid[i] = fork();
		if (info->pid[i] == 0)
		{
			info->i = i;
			ft_run_cmd(info, cmd, env, exp);
		}
		else if (info->pid[i] == -1)
		{
			perror("minishell: fork");
			g_exit_status = 1;
			break ;
		}
		cmd = cmd->next;
		i++;
	}
	close_pipe(info->fds, info->num_cmds);
}
