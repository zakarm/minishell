/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_main_exec.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ael-mouz <ael-mouz@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/02/07 12:19:15 by zmrabet           #+#    #+#             */
/*   Updated: 2023/03/09 15:59:59 by ael-mouz         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

static void	ft_single_command(t_cmd *cmd, t_list **env, t_list **exp)
{
	t_files	fdl;
	int		fd_out;
	int		fd_in;

	fd_out = dup(1);
	fd_in = dup(0);
	fdl.fd_in = -1;
	fdl.fd_out = -1;
	if (!open_file_redirection(cmd->files, &fdl))
		return ;
	if (fdl.fd_in != -1)
		dup2(fdl.fd_in, 0);
	if (fdl.fd_out != -1)
		dup2(fdl.fd_out, 1);
	command_built(cmd, env, exp);
	dup2(fd_in, 0);
	dup2(fd_out, 1);
	close(fdl.fd_out);
	close(fdl.fd_in);
	close(fd_in);
	close(fd_out);
}

static void	ft_run_cmd(t_info *info, t_cmd *cmd, t_list **env, t_list **exp)
{
	signal(SIGINT, SIG_DFL);
	signal(SIGQUIT, SIG_DFL);
	ft_open_file_and_dup(cmd, info->i, info->num_cmds, info->fds);
	close_pipe(info->fds, info->num_cmds);
	if (cmd->value && cmd->value[0])
		command_type(cmd, env, exp);
	else
		exit(0);
}

static void	ft_fork_command(t_info *info, t_cmd *cmd, t_list **env,
		t_list **exp)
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

static void	ft_new_info(int num_cmds, t_info *info)
{
	int	i;

	info->pid = NULL;
	info->fds = NULL;
	info->pid = (pid_t *)malloc(num_cmds * sizeof(pid_t));
	if (!info->pid)
		return ;
	info->fds = (int **)malloc((num_cmds - 1) * sizeof(int *));
	if (!info->fds)
		return ;
	i = -1;
	while (++i < num_cmds - 1)
	{
		info->fds[i] = malloc(2 * sizeof(int));
		if (!info->fds[i])
			return ;
	}
}

void	ft_convert_exit_status(void)
{
	if (WIFEXITED(g_exit_status))
		g_exit_status = WEXITSTATUS(g_exit_status);
	else if (WIFSIGNALED(g_exit_status))
	{
		if (g_exit_status == 11)
			ft_putstr_fd("Segmentation fault : ", 2);
		else if (g_exit_status == 3)
			ft_putstr_fd("Quit: ", 2);
		else if (g_exit_status == 6)
			ft_putstr_fd("sigabort: ", 2);
		else if (g_exit_status == 13)
			ft_putstr_fd("Broken pipe: ", 2);
		if (g_exit_status != 2)
			ft_putnbr_fd(g_exit_status, 2);
		ft_putstr_fd("\n", 2);
		g_exit_status = WTERMSIG(g_exit_status) + 128;
	}
}

void	ft_exec_cmd(t_cmd *cmd, t_list **env, t_list **exp)
{
	t_info	info;
	int		i;

	info.num_cmds = ft_lstsize_cmd(cmd);
	if (isbuiltin(cmd) && info.num_cmds == 1)
	{
		ft_single_command(cmd, env, exp);
		return ;
	}
	ft_new_info(info.num_cmds, &info);
	ft_fork_command(&info, cmd, env, exp);
	i = 0;
	while (i < info.num_cmds)
		waitpid(info.pid[i++], &g_exit_status, 0);
	ft_convert_exit_status();
	signal(SIGINT, &sigint_handler);
	signal(SIGQUIT, SIG_IGN);
	ft_free_fds(info.fds, info.num_cmds);
	free(info.pid);
}
