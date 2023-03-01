/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_export_exec.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zmrabet <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/02/13 13:06:34 by zmrabet           #+#    #+#             */
/*   Updated: 2023/03/01 21:16:21 by zmrabet          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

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

void	equals_case(char *data, t_list **env, t_list **exp)
{
	char	**tab;
	char	**tmp;

	tab = NULL;
	tab = ft_split(data, '=');
	if (!tab)
		return ;
	tmp = ft_export_joiner(tab, data, '=');
	if (tmp)
	{
		ft_matclear(tab);
		tab = tmp;
	}
	if (len_matrix(tab) == 2)
	{
		if (!get_lst_env(*env, tab[0]))
			ft_lstadd_back(env, ft_lstnew(ft_strdup(tab[0]),
					ft_strdup(tab[1])));
		else
			set_env(env, tab[0], ft_strdup(tab[1]));
		if (!get_lst_env(*exp, tab[0]))
			ft_lstadd_back(exp, ft_lstnew(ft_strdup(tab[0]),
					ft_strdup(tab[1])));
		else
			set_env(exp, tab[0], ft_strdup(tab[1]));
	}
	else if (len_matrix(tab) == 1)
	{
		if (ft_strchr(data, '='))
		{
			if (!get_lst_env(*env, tab[0]))
				ft_lstadd_back(env, ft_lstnew(ft_strdup(tab[0]),
						NULL));
			else
				set_env(env, tab[0], ft_strdup(""));
			if (!get_lst_env(*exp, tab[0]))
				ft_lstadd_back(exp, ft_lstnew(ft_strdup(tab[0]),
						NULL));
			else
				set_env(exp, tab[0], ft_strdup(""));
		}
		else if (!get_value_env(*exp, tab[0]))
			ft_lstadd_back(exp, ft_lstnew(ft_strdup(tab[0]), ft_strdup("")));
	}
	ft_matclear(tab);
}

void	join_case(char *data, t_list **env, t_list **exp)
{
	char	**tab;
	char	*trim;
	char	**tmp;

	tab = NULL;
	tab = ft_split(data, '+');
	if (!tab)
		return ;
	tmp = ft_export_joiner(tab, data, '+');
	if (tmp)
	{
		ft_matclear(tab);
		tab = tmp;
	}
	if (len_matrix(tab) == 2)
	{
		trim = ft_strtrim(tab[1], "=");
		if (!get_lst_env(*env, tab[0]))
			ft_lstadd_back(env, ft_lstnew(ft_strdup(tab[0]), ft_strdup(trim)));
		else
			set_env(env, tab[0], ft_strjoin(ft_strdup(get_value_env(*env,
							tab[0])), trim));
		if (!get_lst_env(*exp, tab[0]))
			ft_lstadd_back(exp, ft_lstnew(ft_strdup(tab[0]), ft_strdup(trim)));
		else
			set_env(exp, tab[0], ft_strjoin(ft_strdup(get_value_env(*exp,
							tab[0])), trim));
		free(trim);
	}
	ft_matclear(tab);
}

int	error_checker(char *value, char splited)
{
	int		j;
	char	**data;

	if (value[0] == splited)
		return (0);
	if (ft_strnstr(value, "++=", ft_strlen(value)))
		return (0);
	data = ft_split(value, splited);
	if (data && data[0])
	{
		if ((data[0][0] < 'a' || data[0][0] > 'z') && (data[0][0] < 'A'
				|| data[0][0] > 'Z') && data[0][0] != '_')
			return (ft_matclear(data), 0);
		j = 1;
		while (data[0][j])
		{
			if ((data[0][j] < '0' || data[0][j] > '9') && (data[0][j] < 'a'
					|| data[0][j] > 'z') && (data[0][j] < 'A'
					|| data[0][j] > 'Z') && data[0][j] != '_')
				return (ft_matclear(data), 0);
			j++;
		}
	}
	return (ft_matclear(data), 1);
}

void	sorting_and_print(t_list **exp, char **data)
{
	sort_linked_list(exp);
	if (len_matrix(data) == 1 && !ft_strcmp(data[0], "export"))
		export_printer(exp);
}

void	export_exec(char **data, t_list **env, t_list **exp)
{
	int	i;

	i = 1;
	sorting_and_print(exp, data);
	while (data[i])
	{
		if (ft_strnstr(data[i], "+=", ft_strlen(data[i])))
		{
			if (!error_checker(data[i], '+'))
			{
				printf("minishell: not a valid identifier\n");
				break ;
			}
			join_case(data[i], env, exp);
		}
		else
		{
			if (!error_checker(data[i], '='))
			{
				printf("minishell: not a valid identifier\n");
				break ;
			}
			equals_case(data[i], env, exp);
		}
		i++;
	}
}

// else if (len_matrix(tab) == 1)
	// {
	// 	if (ft_strchr(data, '='))
	// 	{
	// 		if (!get_value_env(*env, tab[0]))
	// 			ft_lstadd_back(env, ft_lstnew(ft_strdup(tab[0]), NULL));
	// 		else
	// 			set_env(env, tab[0], ft_strdup(""));
	// 		if (!get_value_env(*exp, tab[0]))
	// 			ft_lstadd_back(exp, ft_lstnew(ft_strdup(tab[0]),
	// 					ft_strdup("")));
	// 		else
	// 			set_env(exp, tab[0], ft_strdup(""));
	// 	}
	// 	else if (!get_value_env(*exp, tab[0]))
	// 		ft_lstadd_back(exp, ft_lstnew(ft_strdup(tab[0]), ft_strdup("")));
	// }