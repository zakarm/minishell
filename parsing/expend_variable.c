/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expend_variable.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zmrabet <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/02/09 19:33:31 by ael-mouz          #+#    #+#             */
/*   Updated: 2023/02/13 13:09:09 by zmrabet          ###   ########.fr       */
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
	if (!value)
		value = ft_strdup("");
	env = head;
	return (value);
}

void	ft_insert_into(t_list *tokens, char **tab)
{
	int		i;
	t_list	*tmp;

	i = 0;
	tmp = (tokens)->next;
	free(tokens);
	tokens = NULL;
	while (tab[i])
	{
		ft_lexer(&tokens, tab[i]);
		if (tab[i + 1])
			ft_lexer(&tokens, " ");
		i++;
	}
	ft_lstlast(tokens)->next = tmp;
}

void	ft_expend_var(t_list *tokens, t_list *env)
{
	t_list	*list;
	char	*value;
	char	**tab;
	int		i;

	value = NULL;
	list = tokens;
	while (list)
	{
		if (!ft_strcmp(list->key, "<VARIABLE>"))
		{
			value = ft_get_var_value(env, list->value);
			tab = NULL;
			tab = ft_split(value, ' ');
			free(value);
			i = 0;
			while (tab[i])
				printf("value -> %s\n", tab[i++]);
			ft_insert_into(list, tab);
			ft_matclear(tab);
		}
		list = list->next;
	}
}
