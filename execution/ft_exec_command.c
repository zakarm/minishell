/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_exec_command.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ael-mouz <ael-mouz@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/03/01 12:12:13 by ael-mouz          #+#    #+#             */
/*   Updated: 2023/03/09 16:22:20 by ael-mouz         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

static char	*ft_get_cmd_path(t_list *env, char *cmd)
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

static void	executable_comand(t_cmd *cmd, t_list *env)
{
	char	**mat_env;

	mat_env = from_lst_to_matrix(env);
	if (execve(cmd->value[0], cmd->value, mat_env) == -1)
	{
		write(2, "minishell : ", 13);
		write(2, cmd->value[0], ft_strlen(cmd->value[0]));
		if (errno == EACCES)
		{
			write(2, ": Permission denied\n", 21);
			exit(2);
		}
		else if (errno == ENOTDIR)
		{
			write(2, ": Not a directory\n", 19);
			exit(126);
		}
		else
		{
			write(2, ": No such file or directory\n", 29);
			exit(127);
		}
	}
	ft_matclear(mat_env);
}
// {
// 	mat_env = from_lst_to_matrix(env);
// 	if (execve(cmd->value[0], cmd->value, mat_env) == -1)
// 	{
// 		write(2, "minishell : ", 13);
// 		write(2, cmd->value[0], ft_strlen(cmd->value[0]));
// 		if (errno == EACCES)
// 		{
// 			write(2, ": Permission denied\n", 21);
// 			exit(2);
// 		}
// 		else if (errno == ENOTDIR)
// 		{
// 			write(2, ": Not a directory\n", 19);
// 			exit(126);
// 		}
// 		else
// 		{
// 			write(2, ": No such file or directory\n", 29);
// 			exit(127);
// 		}
// 	}
// 	ft_matclear(mat_env);
// }

static void	ft_exec_access_cmd(t_cmd *cmd, t_list *env)
{
	char	*cmdl;
	char	**mat_env;

	if (ft_strchr(cmd->value[0], '/'))
		executable_comand(cmd, env);
	else
	{
		cmdl = ft_get_cmd_path(env, cmd->value[0]);
		if (!cmdl && cmd->value && cmd->value[0])
		{
			ft_fprintf(2, "minishell : ", cmd->value[0],
				": command not found\n");
			exit(127);
		}
		else
		{
			mat_env = from_lst_to_matrix(env);
			execve(cmdl, cmd->value, mat_env);
			ft_matclear(mat_env);
		}
		free(cmdl);
	}
}

static void	command_sys(t_cmd *cmd, t_list *env)
{
	DIR	*dir;

	if (!ft_strcmp(cmd->value[0], ".."))
	{
		ft_fprintf(2, "minishell : ", cmd->value[0], ": command not found\n");
		exit(127);
	}
	if (!ft_strcmp(cmd->value[0], "."))
	{
		ft_fprintf(2, "minishell : ", cmd->value[0],
			"filename argument required\nusage: . filename [arguments]\n");
		exit(2);
	}
	dir = opendir(cmd->value[0]);
	if (dir)
	{
		ft_fprintf(2, "minishell : ", cmd->value[0], ": is a directory\n");
		closedir(dir);
		exit(126);
	}
	else
		ft_exec_access_cmd(cmd, env);
}

void	command_built(t_cmd *cmd, t_list **env, t_list **exp)
{
	if (!ft_strcmp(cmd->value[0], "echo"))
		echo_exec(cmd->value);
	else if (!ft_strcmp(cmd->value[0], "exit"))
		exit_exec(cmd->value);
	else if (!ft_strcmp(cmd->value[0], "export"))
		export_exec(cmd->value, env, exp);
	else if (!ft_strcmp(cmd->value[0], "cd"))
		cd_exec(cmd->value, env, exp);
	else if (!ft_strcmp(cmd->value[0], "pwd"))
		pwd_exec(env);
	else if (!ft_strcmp(cmd->value[0], "unset"))
		ft_unset_exec(cmd->value, env, exp);
	else if (!ft_strcmp(cmd->value[0], "env"))
		ft_env_exec(env);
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
