/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_main_exec.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ael-mouz <ael-mouz@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/02/07 12:19:15 by zmrabet           #+#    #+#             */
/*   Updated: 2023/02/26 17:02:51 by ael-mouz         ###   ########.fr       */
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

void	main_exec(char **exec_data, t_list **env, t_list **exp)
{
	char	**splited;

	splited = NULL;
	if (!ft_strcmp(exec_data[0], "echo"))
		echo_exec("Hello", 1);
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
	else
	{
		splited = ft_split(get_value_env(*env, "PATH"), ':');
		ft_execution(exec_data, env, splited);
	}
}
