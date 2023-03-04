/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_dynamic_var.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ael-mouz <ael-mouz@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/02/23 17:40:25 by zmrabet           #+#    #+#             */
/*   Updated: 2023/03/04 23:09:07 by ael-mouz         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

void	ft_shell_lvl(t_list **env, t_list **exp)
{
	char	*shell_lvl;
	char	*new_shell_lvl;
	int		num;

	new_shell_lvl = NULL;
	shell_lvl = get_value_env(*env, "SHLVL");
	if (!shell_lvl)
	{
		ft_lstadd_back(env, ft_lstnew(ft_strdup("SHLVL"), ft_strdup("1")));
		ft_lstadd_back(exp, ft_lstnew(ft_strdup("SHLVL"), ft_strdup("1")));
	}
	else
	{
		num = ft_atoi(shell_lvl);
		num++;
		if (num > 999 || num < 0)
			num = 0;
		new_shell_lvl = ft_itoa(num);
		set_env(env, "SHLVL", new_shell_lvl);
		set_env(exp, "SHLVL", new_shell_lvl);
		free(new_shell_lvl);
	}
}
