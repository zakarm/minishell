/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_dynamic_var.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ael-mouz <ael-mouz@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/02/23 17:40:25 by zmrabet           #+#    #+#             */
/*   Updated: 2023/02/25 22:30:56 by ael-mouz         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

void	ft_shell_lvl(t_list **env)
{
	char	*shell_lvl;
	char	*new_shell_lvl;
	int		num;

	new_shell_lvl = NULL;
	shell_lvl = get_value_env(*env, "SHLVL");
	if (shell_lvl)
	{
		num = ft_atoi(shell_lvl);
		new_shell_lvl = ft_itoa(num + 1);
		set_env(env, "SHLVL", new_shell_lvl);
		free(new_shell_lvl);
	}
}

// void	ft_shlvl_increment(t_list **env)
// {
// 	char	*shlvl;

// 	shlvl = get_value_env(*env, "SHLVL");
// 	printf("|%s|\n", shlvl);
// 	if (!shlvl)
// 		ft_lstadd_back(env, ft_lstnew(ft_strdup("SHLVL"), ft_strdup("2")));
// 	else
// 	{
// 		while (*env)
// 		{
// 			if (!ft_strcmp("SHLVL", (*env)->key))
// 			{
// 				(*env)->value = ft_itoa(ft_atoi((*env)->value) + 1);
// 				break ;
// 			}
// 			*env = (*env)->next;
// 		}
// 	}
// }
