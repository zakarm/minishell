/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_expend_variable.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ael-mouz <ael-mouz@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/02/09 19:33:31 by ael-mouz          #+#    #+#             */
/*   Updated: 2023/03/08 17:11:43 by ael-mouz         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

static void	ft_from_tab_to_lst(t_list **expanded, char *value)
{
	char	**tab;
	int		i;

	i = 0;
	tab = ft_split(value, ' ');
	while (tab[i])
	{
		ft_add_in_list(expanded, "<COMMAND>", tab[i]);
		if (tab[i + 1])
			ft_add_in_list(expanded, "<SPACE>", " ");
		i++;
	}
	ft_matclear(tab);
	free(value);
}

static void	ft_normal_var(t_list **expanded, t_list *list)
{
	char	*var;

	var = NULL;
	if (!ft_strcmp(list->value, "$") || !ft_strcmp(list->value, "$?")
		|| !ft_issymbol(list->value[1]))
	{
		if (!ft_strcmp(list->value, "$?"))
		{
			free(list->value);
			list->value = ft_itoa(g_exit_status);
		}
		else if (list->value && list->value[0] == '$' && list->value[1] == '?')
		{
			free(list->value);
			var = ft_substr(list->value, 2, ft_strlen(list->value) - 2);
			list->value = ft_strjoin(ft_itoa(g_exit_status), var);
		}
		free(list->key);
		list->key = ft_strdup("<COMMAND>");
	}
	ft_add_in_list(expanded, list->key, list->value);
}

void	ft_remove_var_q(t_list **tokens)
{
	t_list	*list;
	t_list	*new_list;

	new_list = NULL;
	list = *tokens;
	while (list)
	{
		if (!ft_strcmp(list->key, "<VARIABLE>") && !ft_strcmp(list->value, "$")
			&& list->next && (!ft_strcmp(list->next->key, "<DOUBLE-Q>")
				|| !ft_strcmp(list->next->key, "<SINGLE-Q>")))
			list = list->next;
		ft_add_in_list(&new_list, list->key, list->value);
		list = list->next;
	}
	ft_lstclear(tokens);
	*tokens = new_list;
}

void	ft_expend_var(t_list **tokens, t_list *env)
{
	t_list	*list;
	t_list	*expanded;
	char	*value;
	char	*trim;

	list = *tokens;
	expanded = NULL;
	while (list)
	{
		if (!ft_strcmp(list->key, "<VARIABLE>"))
		{
			trim = ft_strtrim(list->value, "$");
			value = get_value_env(env, trim);
			free(trim);
			if (value)
				ft_from_tab_to_lst(&expanded, ft_strdup(value));
			else
				ft_normal_var(&expanded, list);
		}
		else
			ft_add_in_list(&expanded, list->key, list->value);
		list = list->next;
	}
	ft_lstclear(tokens);
	*tokens = expanded;
}
