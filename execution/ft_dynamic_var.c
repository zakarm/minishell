/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_dynamic_var.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zmrabet <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/02/23 17:40:25 by zmrabet           #+#    #+#             */
/*   Updated: 2023/02/26 15:32:47 by zmrabet          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

void	ft_shell_lvl(t_list **env)
{
	char	*shell_lvl;
	char	*new_shell_lvl;

	new_shell_lvl = NULL;
	shell_lvl = get_value_env(*env, "SHLVL");
	if (!shell_lvl)
		ft_lstadd_back(env, ft_lstnew(ft_strdup("SHLVL"), ft_strdup("1")));
	else
	{
		new_shell_lvl = ft_itoa(ft_atoi(shell_lvl) + 1);
		set_env(env, "SHLVL", new_shell_lvl);
		free(new_shell_lvl);
	}
}
