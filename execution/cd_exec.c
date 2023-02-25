/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cd_exec.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ael-mouz <ael-mouz@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/02/24 14:59:50 by ael-mouz          #+#    #+#             */
/*   Updated: 2023/02/25 22:10:36 by ael-mouz         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

void	set_env(t_list **env, char *key, char *new_value)
{
	t_list	*list;

	list = *env;
	while (list && ft_strcmp((list)->key, key))
	{
		list = (list)->next;
	}
	if (list && new_value)
	{
		free((list)->value);
		(list)->value = ft_strdup(new_value);
	}
}

void	cd_home(t_list **env)
{
	char	*env_home;

	env_home = get_value_env(*env, "HOME");
	if (env_home)
	{
		if (chdir(env_home) != 0)
		{
			write(2, "minishell: cd : ", 16);
			perror(env_home);
		}
	}
	else
		write(2, "minishell: cd : HOME not set\n", 30);
}

void	concat_pwd(t_list **env, char *cmd)
{
	char	*env_pwd;
	char	*pwd;
	char	*new_pwd;
	char	*cmd_;

	env_pwd = get_value_env(*env, "PWD");
	if (env_pwd)
	{
		cmd_ = ft_strdup(cmd);
		pwd = ft_strdup(env_pwd);
		new_pwd = ft_strjoin(pwd, "/");
		new_pwd = ft_strjoin(new_pwd, cmd_);
		set_env(env, "PWD", new_pwd);
		free(new_pwd);
		free(cmd_);
	}
}

void	set_pwd(t_list **env, char *old_pwd, char *cmd)
{
	char	*cwd;

	cwd = getcwd(0, 0);
	if (!cwd)
	{
		write(2, "cd : ", 6);
		perror("error retrieving current directory: getcwd:\
		cannot access parent directories: ");
		concat_pwd(env, cmd);
	}
	else
		set_env(env, "PWD", cwd);
	set_env(env, "OLDPWD", old_pwd);
	free(cwd);
	free(old_pwd);
}

void	cd_exec(char **cmd, t_list **env)
{
	char	*old_pwd;

	if (!cmd[0])
		return ;
	else if (!cmd[1])
		cd_home(env);
	else
	{
		old_pwd = getcwd(0, 0);
		if (chdir(cmd[1]) != 0)
		{
			write(2, "minishell: cd : ", 16);
			perror(cmd[1]);
		}
		else
			set_pwd(env, old_pwd, cmd[1]);
	}
}
