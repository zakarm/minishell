/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expend_variable.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zmrabet <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/02/09 19:33:31 by ael-mouz          #+#    #+#             */
/*   Updated: 2023/02/16 16:43:21 by zmrabet          ###   ########.fr       */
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

void	ft_insert_into(t_list *tokens, char **tab)
{
	int		i;
	t_list	*next;

	i = 0;
	if (!tokens->prev)
		return ;
	next = tokens->next;
	free(tokens->key);
	free(tokens->value);
	free(tokens);
	tokens = NULL;
	while (tab[i])
	{
		ft_lexer(&tokens, ft_strdup(tab[i]));
		if (tab[i + 1])
			ft_lexer(&tokens, ft_strdup(" "));
		i++;
	}
	ft_lstlast(tokens)->next = next;
	//printf("%s\n", next->key);
	//ft_remove(&tokens, "<VARIABLE>");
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
			// if (list->prev && !ft_strcmp(list->prev->key, "<HERDOC>"))
			// 	return ;
			// if (list->prev && list->prev->prev && !ft_strcmp(list->prev->key,
			// 		"<SPACE>") && !ft_strcmp(list->prev->prev->key, "<HERDOC>"))
			// 	return ;
			value = ft_get_var_value(env, list->value);
			if (value)
			{
				tab = ft_split(value, ' ');
				ft_insert_into(list, tab);
				ft_matclear(tab);
				free(value);
			}
		}
		list = list->next;
	}
}

// void	ft_limatexpandawch(t_list **tokens)
// {
// 	t_list	*data;
// 	data = *tokens;
// 	while (data)
// 	{
// 		if (data && !ft_strcmp(data->key, "<VARIABLE>"))
// 		{
// 			free(data->key);
// 			free(data->value);
// 			data->key = ft_strdup("");
// 			data->value = ft_strdup("");
// 		}
// 		data = data->next;
// 	}
// }