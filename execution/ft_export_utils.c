/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_export_utils.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zmrabet <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/02/28 14:18:03 by zmrabet           #+#    #+#             */
/*   Updated: 2023/03/08 19:17:42 by zmrabet          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

char	**ft_export_joiner(char **tab, char *data, char splited)
{
	char	**tmp;
	char	*char_tmp;

	tmp = NULL;
	char_tmp = NULL;
	if (len_char(data, splited) >= 2)
	{
		tmp = (char **)malloc(sizeof(char *) * (3));
		if (!tmp)
			return (NULL);
		tmp[0] = ft_strdup(tab[0]);
		char_tmp = ft_strchr(data, splited);
		tmp[1] = ft_strdup(&(*char_tmp) + 1);
		tmp[2] = NULL;
		return (tmp);
	}
	return (NULL);
}

void	export_printer(t_list **exp)
{
	t_list	*lst;
	char	*env_ignored;
	int		bool;

	lst = *exp;
	env_ignored = getenv("PATH");
	while (lst)
	{
		bool = 0;
		if (!env_ignored && !ft_strcmp(lst->key, "PATH") && !ft_strcmp(lst->key,
				"/usr/gnu/bin:/usr/local/bin:/bin:/usr/bin:."))
			bool = 1;
		if (bool == 0)
		{
			if (lst->value)
				printf("declare -x %s=\"%s\"\n", lst->key, lst->value);
			else
				printf("declare -x %s\n", lst->key);
		}
		lst = lst->next;
	}
}

int	len_matrix(char **matrix)
{
	int	i;

	i = 0;
	if (!matrix)
		return (i);
	while (matrix[i])
		i++;
	return (i);
}

void	equals_case_2(t_list **exp, t_list **env, char **tab)
{
	if (!get_lst_env(*env, tab[0]))
		ft_lstadd_back(env, ft_lstnew(ft_strdup(tab[0]), ft_strdup(tab[1])));
	else
		set_env(env, tab[0], ft_strdup(tab[1]));
	if (!get_lst_env(*exp, tab[0]))
		ft_lstadd_back(exp, ft_lstnew(ft_strdup(tab[0]), ft_strdup(tab[1])));
	else
		set_env(exp, tab[0], ft_strdup(tab[1]));
}

void	equals_case_1(t_list **exp, t_list **env, char **tab)
{
	if (!get_lst_env(*env, tab[0]))
		ft_lstadd_back(env, ft_lstnew(ft_strdup(tab[0]), NULL));
	else
		set_env(env, tab[0], ft_strdup(""));
	if (!get_lst_env(*exp, tab[0]))
		ft_lstadd_back(exp, ft_lstnew(ft_strdup(tab[0]), NULL));
	else
		set_env(exp, tab[0], ft_strdup(""));
}
