/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_env_exec.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zmrabet <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/02/27 15:59:06 by zmrabet           #+#    #+#             */
/*   Updated: 2023/03/08 20:48:54 by zmrabet          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

static void	env_printer(t_list **env)
{
	t_list	*lst;
	char	*env_ignored;
	int		bool;

	lst = *env;
	env_ignored = getenv("PATH");
	while (lst)
	{
		bool = 0;
		if (!env_ignored && !ft_strcmp(lst->key, "PATH") && !ft_strcmp(lst->key,
				"/usr/gnu/bin:/usr/local/bin:/bin:/usr/bin:."))
			bool = 1;
		if (bool == 0)
		{
			if (lst->value)
				printf("%s=%s\n", lst->key, lst->value);
			else
				printf("%s=\n", lst->key);
		}
		lst = lst->next;
	}
}

void	ft_env_exec(t_list **env)
{
	g_exit_status = 0;
	if (env && *env)
		env_printer(env);
}
