/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_dynamic_var.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zmrabet <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/02/23 17:40:25 by zmrabet           #+#    #+#             */
/*   Updated: 2023/03/07 15:50:59 by zmrabet          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

static void	ft_set_shell_lvl(t_list **env, t_list **exp, char *shell_lvl)
{
	char	*new_shell_lvl;
	int		num;

	new_shell_lvl = NULL;
	if (ft_isallnum(shell_lvl))
		num = ft_atoi(shell_lvl);
	else
		num = 0;
	num++;
	if (num > 999)
	{
		printf("warning: shell level %d too high, resetting to 1\n", num);
		num = 1;
	}
	else if (num < 0)
		num = 0;
	new_shell_lvl = ft_itoa(num);
	set_env(env, "SHLVL", new_shell_lvl);
	set_env(exp, "SHLVL", new_shell_lvl);
	free(new_shell_lvl);
}

void	ft_shell_lvl(t_list **env, t_list **exp)
{
	char	*shell_lvl;

	shell_lvl = get_value_env(*env, "SHLVL");
	if (!shell_lvl)
	{
		ft_lstadd_back(env, ft_lstnew(ft_strdup("SHLVL"), ft_strdup("1")));
		ft_lstadd_back(exp, ft_lstnew(ft_strdup("SHLVL"), ft_strdup("1")));
	}
	else
		ft_set_shell_lvl(env, exp, shell_lvl);
}
