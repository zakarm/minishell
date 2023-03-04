/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_execution_utils.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ael-mouz <ael-mouz@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/02/26 13:00:09 by zmrabet           #+#    #+#             */
/*   Updated: 2023/03/04 23:14:07 by ael-mouz         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

char	*get_value_env(t_list *env, char *key)
{
	while (env)
	{
		if (!ft_strcmp(env->key, key))
			return (env->value);
		env = env->next;
	}
	return (NULL);
}

t_list	*get_lst_env(t_list *env, char *key)
{
	while (env)
	{
		if (!ft_strcmp(env->key, key))
			return (env);
		env = env->next;
	}
	return (NULL);
}

char	**from_lst_to_matrix(t_list *env)
{
	char	**env_tab;
	char	*join;
	int		size;
	int		i;

	i = 0;
	size = ft_lstsize(env);
	env_tab = (char **)malloc(sizeof(char *) * (size + 1));
	if (!env_tab)
		return (NULL);
	while (env)
	{
		join = ft_strjoin(ft_strdup(env->key), "=");
		env_tab[i] = ft_strjoin(join, env->value);
		i++;
		env = env->next;
	}
	env_tab[i] = NULL;
	return (env_tab);
}
