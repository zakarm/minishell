/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_pwd_exec.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ael-mouz <ael-mouz@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/02/07 11:21:39 by zmrabet           #+#    #+#             */
/*   Updated: 2023/03/08 16:00:25 by ael-mouz         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

void	pwd_exec(t_list **env)
{
	char	*env_pwd;
	char	*pwd;
	char	current_path[1024];

	g_exit_status = 0;
	env_pwd = get_value_env(*env, "PWD");
	pwd = NULL;
	if (getcwd(current_path, sizeof(current_path)) != NULL)
		printf("%s\n", current_path);
	else if (env_pwd)
		printf("%s\n", env_pwd);
	else
		g_exit_status = 1;
}
