/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pwd_exec.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ael-mouz <ael-mouz@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/02/07 11:21:39 by zmrabet           #+#    #+#             */
/*   Updated: 2023/02/27 06:28:20 by ael-mouz         ###   ########.fr       */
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

void	pwd_exec(t_list **env)
{
	char	*env_pwd;
	char	*pwd;

	pwd = NULL;
	env_pwd = NULL;
	env_pwd = getcwd(NULL, 0);
	if (!env_pwd)
	{
		pwd = get_value_env(*env, "PWD");
		if (pwd)
			env_pwd = ft_strdup(pwd);
		if (!env_pwd)
			env_pwd = getenv("PWD");
	}
	if (env_pwd)
		printf("hello %s\n", env_pwd);
	free(env_pwd);
}
