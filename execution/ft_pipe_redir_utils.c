/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_pipe_redir_utils.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ael-mouz <ael-mouz@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/03/04 18:42:12 by ael-mouz          #+#    #+#             */
/*   Updated: 2023/03/09 16:26:46 by ael-mouz         ###   ########.fr       */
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

void	ft_free_fds(int **fds, int num_cmds)
{
	int	i;

	i = 0;
	while (i < num_cmds - 1)
	{
		free(fds[i]);
		i++;
	}
	free(fds);
}

int	isbuiltin(t_cmd *cmd)
{
	if (!ft_strcmp(cmd->value[0], "echo") || !ft_strcmp(cmd->value[0], "exit")
		|| !ft_strcmp(cmd->value[0], "export") || !ft_strcmp(cmd->value[0],
			"cd") || !ft_strcmp(cmd->value[0], "pwd")
		|| !ft_strcmp(cmd->value[0], "unset") || !ft_strcmp(cmd->value[0],
			"env"))
		return (1);
	return (0);
}

void	command_type(t_cmd *cmd, t_list **env, t_list **exp)
{
	if (isbuiltin(cmd))
	{
		command_built(cmd, env, exp);
		exit(g_exit_status);
	}
	else
		command_sys(cmd, *env);
}
