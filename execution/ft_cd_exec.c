/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_cd_exec.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ael-mouz <ael-mouz@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/02/24 14:59:50 by ael-mouz          #+#    #+#             */
/*   Updated: 2023/03/08 16:14:26 by ael-mouz         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

static void	concat_pwd(t_list **env, t_list **exp, char *cmd)
{
	char	*env_pwd;
	char	*pwd;
	char	*new_pwd;
	char	*cmd_;

	env_pwd = get_value_env(*env, "PWD");
	if (env_pwd && cmd)
	{
		cmd_ = ft_strdup(cmd);
		pwd = ft_strdup(env_pwd);
		new_pwd = ft_strjoin(pwd, "/");
		new_pwd = ft_strjoin(new_pwd, cmd_);
		set_env(env, "PWD", new_pwd);
		set_env(exp, "PWD", new_pwd);
		free(new_pwd);
		free(cmd_);
	}
}

static void	set_pwd(t_list **env, t_list **exp, char *old_pwd, char *cmd)
{
	char	*cwd;

	cwd = getcwd(0, 0);
	if (!cwd)
	{
		write(2, "cd : ", 6);
		perror("error retrieving current directory: getcwd: \
cannot access parent directories: ");
		g_exit_status = 1;
		concat_pwd(env, exp, cmd);
	}
	else
	{
		set_env(env, "PWD", cwd);
		set_env(exp, "PWD", cwd);
	}
	set_env(env, "OLDPWD", old_pwd);
	set_env(exp, "OLDPWD", old_pwd);
	free(cwd);
	free(old_pwd);
}

static void	cd_home(t_list **env, t_list **exp, char *old_pwd, char *cmd)
{
	char	*env_home;

	env_home = get_value_env(*env, "HOME");
	if (env_home)
	{
		if (chdir(env_home) != 0)
		{
			write(2, "minishell: cd : ", 16);
			g_exit_status = 1;
			perror(env_home);
		}
		else
			set_pwd(env, exp, old_pwd, cmd);
	}
	else
		write(2, "minishell: cd : HOME not set\n", 30);
}

static void	cd_old_pwd(t_list **env, t_list **exp, char *old_pwd, char *cmd)
{
	char	*env_old_pwd;

	env_old_pwd = get_value_env(*env, "OLDPWD");
	if (env_old_pwd)
	{
		if (chdir(env_old_pwd) != 0)
		{
			write(2, "minishell: cd : ", 16);
			g_exit_status = 1;
			perror(env_old_pwd);
		}
		else
		{
			printf("%s\n", env_old_pwd);
			set_pwd(env, exp, old_pwd, cmd);
			set_pwd(env, exp, old_pwd, cmd);
		}
	}
	else
		write(2, "minishell: cd : OLDPWD not set\n", 32);
}

void	cd_exec(char **cmd, t_list **env, t_list **exp )
{
	char	*old_pwd;

	old_pwd = NULL;
	old_pwd = getcwd(0, 0);
	g_exit_status = 0;
	if (!cmd[0])
		return ;
	else if (!cmd[1] || !ft_strcmp(cmd[1], "~"))
		cd_home(env, exp, old_pwd, cmd[1]);
	else if (!ft_strcmp(cmd[1], "-"))
		cd_old_pwd(env, exp, old_pwd, cmd[1]);
	else
	{
		if (chdir(cmd[1]) != 0)
		{
			write(2, "minishell: cd : ", 16);
			g_exit_status = 1;
			free(old_pwd);
			perror(cmd[1]);
		}
		else
			set_pwd(env, exp, old_pwd, cmd[1]);
	}
}
