/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_pwd_exec.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ael-mouz <ael-mouz@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/02/07 11:21:39 by zmrabet           #+#    #+#             */
/*   Updated: 2023/03/07 21:18:37 by ael-mouz         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

void	pwd_exec(t_list **env)
{
	char	*env_pwd;
	char	*pwd;

	g_exit_status = 0;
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
		printf("%s\n", env_pwd);
	else
		g_exit_status = 0;
	free(env_pwd);
}
