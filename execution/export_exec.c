/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   export_exec.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zmrabet <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/02/13 13:06:34 by zmrabet           #+#    #+#             */
/*   Updated: 2023/02/27 17:23:13 by zmrabet          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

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

void	export_printer(t_list **exp)
{
	t_list	*lst;

	lst = *exp;
	while (lst)
	{
		if (lst->value)
			printf("declare -x %s=\"%s\"\n", lst->key, lst->value);
		else
			printf("declare -x %s\n", lst->key);
		lst = lst->next;
	}
}

void	export_exec(char **data, t_list **env, t_list **exp)
{
	int		i;
	int		len_tab;
	char	**tab;

	i = 1;
	tab = NULL;
	sort_linked_list(exp);
	if (len_matrix(data) == 1 && !ft_strcmp(data[0], "export"))
		export_printer(exp);
	while (data[i])
	{
		tab = ft_split(data[i], '=');
		if (!tab)
			return ;
		len_tab = len_matrix(tab);
		if (len_matrix(tab) == 2)
		{
			if (!get_value_env(*env, tab[0]))
			{
				ft_lstadd_back(env, ft_lstnew(ft_strdup(tab[0]),
						ft_strdup(tab[1])));
				ft_lstadd_back(exp, ft_lstnew(ft_strdup(tab[0]),
						ft_strdup(tab[1])));
			}
			else if (get_value_env(*env, tab[0]))
			{
				set_env(env, tab[0], ft_strdup(tab[1]));
				set_env(exp, tab[0], ft_strdup(tab[1]));
			}
		}
		else if (len_matrix(tab) == 1)
		{
			if (ft_strchr(data[i], '='))
			{
				if (!get_value_env(*env, tab[0]))
				{
					ft_lstadd_back(exp, ft_lstnew(ft_strdup(tab[0]),
							ft_strdup("")));
					ft_lstadd_back(env, ft_lstnew(ft_strdup(tab[0]),
							NULL));
				}
				else if (get_value_env(*env, tab[0]))
				{
					set_env(env, tab[0], ft_strdup(""));
					set_env(exp, tab[0], ft_strdup(""));
				}
			}
			else if (!get_value_env(*exp, tab[0]))
				ft_lstadd_back(exp, ft_lstnew(ft_strdup(tab[0]), NULL));
		}
		ft_matclear(tab);
		i++;
	}
}
