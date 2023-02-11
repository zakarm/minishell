/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expend_variable.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ael-mouz <ael-mouz@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/02/09 19:33:31 by ael-mouz          #+#    #+#             */
/*   Updated: 2023/02/11 23:40:55 by ael-mouz         ###   ########.fr       */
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

void	ft_expend_var(t_list *tokens, t_list *env)
{
	t_list	*list;
	char	*expend;
	char	*value;
	char	**tab;
	int		i;

	expend = NULL;
	value = NULL;
	list = tokens;
	while (list)
	{
		if (!ft_strcmp(list->key, "<VARIABLE>"))
		{
			expend = list->value;
			value = ft_get_var_value(env, expend);
			tab = NULL;
			tab = ft_split(value, ' ');
			free(value);
			i = 0;
			while (tab[i])
				printf("value -> %s\n", tab[i++]);
		}
		list = list->next;
	}
}
