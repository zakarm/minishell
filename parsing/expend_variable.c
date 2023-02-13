/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expend_variable.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zmrabet <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/02/09 19:33:31 by ael-mouz          #+#    #+#             */
/*   Updated: 2023/02/13 19:04:04 by zmrabet          ###   ########.fr       */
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
	// if (!value)
	// 	value = ft_strdup("");
	env = head;
	return (value);
}

void	ft_insert_into(t_list *tokens, char **tab)
{
	int		i;
	t_list	*next;
	t_list	*tmp;

	i = 0;
	next = tokens->next;
	tmp = tokens;
	free(tokens->key);
	free(tokens->value);
	free(tokens);
	tokens = NULL;
	while (tab[i])
	{
		ft_lexer(&tokens, tab[i]);
		if (tab[i + 1])
			ft_lexer(&tokens, " ");
		i++;
	}
	ft_lstlast(tokens)->next = next;
}

void	ft_limatexpandawch(t_list **tokens)
{
	t_list	*data;
	t_list	*prev;
	t_list	*next;

	data = *tokens;
	prev = NULL;
	while (data)
	{
		if (!ft_strcmp(data->key, "<VARIABLE>"))
			break ;
		data = data->next;
	}
	if (data && !ft_strcmp(data->key, "<VARIABLE>"))
	{
		prev = data->prev;
		next = data->next;
		printf("%s", data->key);
		if (next)
			prev->next = next;
		// free(data->key);
		// free(data->value);
		// free(data);
		data->key = NULL;
		data->value = NULL;
		data = NULL;
	}
}

void	ft_expend_var(t_list *tokens, t_list *env)
{
	t_list	*list;
	char	*value;
	char	**tab;

	list = tokens;
	while (list)
	{
		if (!ft_strcmp(list->key, "<VARIABLE>"))
		{
			if (list->prev && ft_strcmp(list->prev->key, "<HERDOC>"))
				return ;
			if (list->prev && list->prev->prev
				&& !ft_strcmp(list->prev->prev->key, "<HERDOC>")
				&& !ft_strcmp(list->prev->key, "<SPACE>"))
				return ;
			value = ft_get_var_value(env, list->value);
			if (value)
			{
				tab = ft_split(value, ' ');
				free(value);
				ft_insert_into(list, tab);
				ft_matclear(tab);
			}
		}
		list = list->next;
	}
	//ft_limatexpandawch(&tokens);
}
