/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pwd_exec.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ael-mouz <ael-mouz@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/02/07 11:21:39 by zmrabet           #+#    #+#             */
/*   Updated: 2023/02/25 22:35:08 by ael-mouz         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

void	pwd_exec(t_list **env)
{
	char	*env_pwd;

	env_pwd = NULL;
	env_pwd = getcwd(NULL, 0);
	if (!env_pwd)
	{
		env_pwd = ft_strdup(get_value_env(*env, "PWD"));
		if (!env_pwd)
			env_pwd = getenv("PWD");
	}
	if (env_pwd)
		printf("hello %s\n", env_pwd);
	free(env_pwd);
}
