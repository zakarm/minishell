/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_env_exec.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zmrabet <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/02/27 15:59:06 by zmrabet           #+#    #+#             */
/*   Updated: 2023/02/27 17:33:31 by zmrabet          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

static void	env_printer(t_list **env)
{
	t_list	*lst;

	lst = *env;
	while (lst)
	{
		if (lst->value)
			printf("%s=%s\n", lst->key, lst->value);
		else
			printf("declare -x %s\n", lst->key);
		lst = lst->next;
	}
}

void	ft_env_exec(t_list **env)
{
	if (env && *env)
		env_printer(env);
}
