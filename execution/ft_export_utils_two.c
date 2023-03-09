/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_export_utils_two.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zmrabet <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/03/02 15:38:51 by zmrabet           #+#    #+#             */
/*   Updated: 2023/03/08 23:22:01 by zmrabet          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

static void	value_checker(t_list **linked,	char *key, char **tmp)
{
	*tmp = get_value_env(*linked, key);
	if (!*tmp)
		*tmp = ft_strdup("");
	else
		*tmp = ft_strdup(*tmp);
}

static void	ft_free_joiner_tmp(char *tmp, char *joiner)
{
	free(tmp);
	free(joiner);
}

void	join_case_1(t_list **exp, t_list **env, char **tab)
{
	char	*trim;
	char	*joiner;
	char	*tmp;

	trim = ft_strdup(ft_strchr(tab[1], '='));
	if (!get_lst_env(*env, tab[0]))
		ft_lstadd_back(env, ft_lstnew(ft_strdup(tab[0]), ft_strdup(&trim[1])));
	else
	{
		value_checker(env, tab[0], &tmp);
		joiner = ft_strjoin(ft_strdup(tmp), &trim[1]);
		set_env(env, tab[0], joiner);
		ft_free_joiner_tmp(tmp, joiner);
	}
	if (!get_lst_env(*exp, tab[0]))
		ft_lstadd_back(exp, ft_lstnew(ft_strdup(tab[0]), ft_strdup(&trim[1])));
	else
	{	
		value_checker(exp, tab[0], &tmp);
		joiner = ft_strjoin(ft_strdup(tmp), &trim[1]);
		set_env(exp, tab[0], joiner);
		ft_free_joiner_tmp(tmp, joiner);
	}
	free(trim);
}

void	sort_linked_list(t_list **exp)
{
	t_list	*lst;
	t_list	*lstn;
	char	*swap;

	lst = *exp;
	while (lst)
	{
		lstn = *exp;
		while (lstn)
		{
			if (ft_strcmp(lst->key, lstn->key) < 0)
			{
				swap = lst->value;
				lst->value = lstn->value;
				lstn->value = swap;
				swap = lst->key;
				lst->key = lstn->key;
				lstn->key = swap;
			}
			lstn = lstn->next;
		}
		lst = lst->next;
	}
}

int	test_underscord(char *s, char *under, t_list **exp, char **tab)
{
	if (!ft_strcmp(s, under))
	{
		ft_remove(exp, under);
		ft_matclear(tab);
		return (0);
	}
	return (1);
}
