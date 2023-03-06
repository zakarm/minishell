/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_pwd_exec.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ael-mouz <ael-mouz@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/02/07 11:21:39 by zmrabet           #+#    #+#             */
/*   Updated: 2023/03/06 18:30:49 by ael-mouz         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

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
		printf("%s\n", env_pwd);
	free(env_pwd);
}
