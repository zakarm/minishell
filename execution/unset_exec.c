/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   unset_exec.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ael-mouz <ael-mouz@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/02/25 22:09:31 by ael-mouz          #+#    #+#             */
/*   Updated: 2023/02/26 18:14:59 by ael-mouz         ###   ########.fr       */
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
		ft_lstadd_back(new_env, ft_lstnew(ft_strdup(list->key),
			ft_strdup(list->value)));
		list = list->next;
	}
	list = *exp;
}
