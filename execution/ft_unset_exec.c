/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_unset_exec.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ael-mouz <ael-mouz@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/02/25 22:09:31 by ael-mouz          #+#    #+#             */
/*   Updated: 2023/02/28 22:37:44 by ael-mouz         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

void	unset_exec(t_list **env, t_list **exp, char **cmd)
{
	t_list	**new_env;
	t_list	**new_exp;
	t_list	*list;

	new_env = NULL;
	new_exp = NULL;
	(void)cmd;
	list = *env;
	while (list)
	{
		ft_add_in_list(new_env, list->key, list->value);
		list = list->next;
	}
	list = *exp;
}
