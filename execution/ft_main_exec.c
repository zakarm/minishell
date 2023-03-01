/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_main_exec.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zmrabet <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/02/07 12:19:15 by zmrabet           #+#    #+#             */
/*   Updated: 2023/03/01 22:54:28 by zmrabet          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

char	*get_value_env(t_list *env, char *key)
{
	while (env)
	{
		if (!ft_strcmp(env->key, key))
			return (env->value);
		env = env->next;
	}
	return (NULL);
}

t_list	*get_lst_env(t_list *env, char *key)
{
	while (env)
	{
		if (!ft_strcmp(env->key, key))
			return (env);
		env = env->next;
	}
	return (NULL);
}

void	main_exec(char **exec_data, t_list **files, t_list **env, t_list **exp)
{
	char	**splited;
	t_files	fd;

	fd.fd_in = -1;
	fd.fd_out = -1;
	splited = NULL;
	// if (open_file_and_dup(*files, &fd))
	// {
		if (!ft_strcmp(exec_data[0], "echo"))
			echo_exec(exec_data);
		else if (!ft_strcmp(exec_data[0], "exit"))
			exit_exec();
		else if (!ft_strcmp(exec_data[0], "export"))
			export_exec(exec_data, env, exp);
		else if (!ft_strcmp(exec_data[0], "cd"))
			cd_exec(exec_data, env);
		else if (!ft_strcmp(exec_data[0], "pwd"))
			pwd_exec(env);
		else if (!ft_strcmp(exec_data[0], "unset"))
			unset_exec(env, exp, exec_data);
		else if (!ft_strcmp(exec_data[0], "env"))
			ft_env_exec(env);
		else
		{
			splited = ft_split(get_value_env(*env, "PATH"), ':');
			ft_execution(exec_data, env, splited);
		}
	// }
}
