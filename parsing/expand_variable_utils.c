/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expand_variable_utils.c                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zmrabet <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/02/19 17:06:53 by zmrabet           #+#    #+#             */
/*   Updated: 2023/02/19 17:17:31 by zmrabet          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

static void	ft_from_tab_to_lst(t_list **expanded, char *value)
{
	char	**tab;
	int		i;

	i = 0;
	tab = ft_split(value, ' ');
	while (tab[i])
	{
		ft_lstadd_back(expanded, ft_lstnew(ft_strdup("<COMMAND>"),
				ft_strdup(tab[i])));
		if (tab[i + 1])
			ft_lstadd_back(expanded, ft_lstnew(ft_strdup("<SPACE>"),
					ft_strdup(" ")));
		i++;
	}
	ft_matclear(tab);
	free(value);
}

void	expanded_null_test(t_list **tokens, t_list	*expanded)
{
	if (expanded)
	{
		ft_lstclear(tokens);
		*tokens = expanded;
	}
}

void	ft_expend_var(t_list **tokens, t_list *env)
{
	t_list	*list;
	char	*value;
	t_list	*expanded;

	list = *tokens;
	expanded = NULL;
	while (list)
	{
		if (!ft_strcmp(list->key, "<VARIABLE>"))
		{
			value = ft_get_var_value(env, list->value);
			if (value)
				ft_from_tab_to_lst(&expanded, value);
			else if (!ft_strcmp(list->value, "$"))
			{
				free(list->key);
				list->key = ft_strdup("<COMMAND>");
			}
		}
		else
			ft_lstadd_back(&expanded, ft_lstnew(ft_strdup(list->key),
					ft_strdup(list->value)));
		list = list->next;
	}
	expanded_null_test(tokens, expanded);
}
