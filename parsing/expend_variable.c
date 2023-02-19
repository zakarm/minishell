/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expend_variable.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zmrabet <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/02/09 19:33:31 by ael-mouz          #+#    #+#             */
/*   Updated: 2023/02/19 16:40:10 by zmrabet          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

char	*ft_get_var_value(t_list *env, char *var)
{
	t_list	*head;
	char	*value;

	head = env;
	value = NULL;
	while (env)
	{
		if (!ft_strcmp(&var[1], env->key))
			value = ft_strdup(env->value);
		env = env->next;
	}
	env = head;
	return (value);
}

void	ft_free_chars(t_list *list)
{
	free(list->key);
	free(list->value);
}

void	ft_expend_var(t_list *tokens, t_list *env)
{
	t_list	*list;
	char	*value;

	list = tokens;
	while (list)
	{
		if (!ft_strcmp(list->key, "<VARIABLE>"))
		{
			value = ft_get_var_value(env, list->value);
			if (value)
			{
				ft_free_chars(list);
				list->key = ft_strdup("<COMMAND>");
				list->value = ft_strdup(value);
				free(value);
			}
			else if (!ft_strcmp(list->value, "$"))
			{
				free(list->key);
				list->key = ft_strdup("<COMMAND>");
			}
		}
		list = list->next;
	}
}

void	ft_expend_var_2(t_list **tokens, t_list *env)
{
	t_list	*list;
	char	*value;
	t_list 	*expanded;
	char 	**tab;
	int		i;

	list = *tokens;
	expanded = NULL;
	while (list)
	{
		if (!ft_strcmp(list->key, "<VARIABLE>"))
		{
			value = ft_get_var_value(env, list->value);
			if (value)
			{
				i = 0;
				tab = ft_split(value, ' ');
				while (tab[i])
				{
					ft_lstadd_back(&expanded, ft_lstnew(ft_strdup("<COMMAND>"), ft_strdup(tab[i])));
					if (tab[i + 1])
						ft_lstadd_back(&expanded, ft_lstnew(ft_strdup("<SPACE>"), ft_strdup(" ")));
					i++;
				}
				ft_matclear(tab);
				// ft_free_chars(list);
				// list->key = ft_strdup("<COMMAND>");
				// list->value = ft_strdup(value);
				free(value);
			}
			else if (!ft_strcmp(list->value, "$"))
			{
				free(list->key);
				list->key = ft_strdup("<COMMAND>");
			}
		}
		else
			ft_lstadd_back(&expanded, ft_lstnew(ft_strdup(list->key), ft_strdup(list->value)));
		list = list->next;
	}
	if (expanded)
	{
		ft_lstclear(tokens);
		*tokens = expanded;
	}
}
