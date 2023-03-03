/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_exec.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ael-mouz <ael-mouz@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/03/01 12:12:13 by ael-mouz          #+#    #+#             */
/*   Updated: 2023/03/03 21:25:14 by ael-mouz         ###   ########.fr       */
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

void	ft_exec_cmd_(t_cmd *cmd, t_list *env)
{
	char	*cmdl;
	char	**mat_env;

	if (!access(cmd->value[0], F_OK) && !access(cmd->value[0], X_OK))
	{
		mat_env = from_lst_to_matrix(env);
		execve(cmd->value[0], cmd->value, mat_env);
		ft_matclear(mat_env);
	}
	else
	{
		cmdl = ft_get_cmd_path(env, cmd->value[0]);
		if (!cmdl)
			printf("minishell : %s: command not found\n",
				cmd->value[0]);
		else
		{
			mat_env = from_lst_to_matrix(env);
			execve(cmdl, cmd->value, mat_env);
			ft_matclear(mat_env);
		}
		free(cmdl);
	}
}

void	command_sys(t_cmd *cmd, t_list **env)
{
	if (!opendir(cmd->value[0]))
		ft_exec_cmd_(cmd, *env);
	else
		printf("minishell : %s:is a directory\n", cmd->value[0]);
}

void	command_built(t_cmd *cmd, t_list **env, t_list **exp)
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
}

void	command_type(t_cmd *cmd, t_list **env, t_list **exp)
{
	if (!ft_strcmp(cmd->value[0], "echo") || !ft_strcmp(cmd->value[0], "exit")
		|| !ft_strcmp(cmd->value[0], "export") || !ft_strcmp(cmd->value[0],
			"cd") || !ft_strcmp(cmd->value[0], "pwd")
		|| !ft_strcmp(cmd->value[0], "unset") || !ft_strcmp(cmd->value[0],
			"env"))
		command_built(cmd, env, exp);
	else
		command_sys(cmd, env);
	exit(1);
}
