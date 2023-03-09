/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_export_exec.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zmrabet <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/02/13 13:06:34 by zmrabet           #+#    #+#             */
/*   Updated: 2023/03/09 14:06:38 by zmrabet          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

static void	equals_case(char *data, t_list **env, t_list **exp)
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
	if (!test_underscord(tab[0], "_", exp, tab))
		return ;
	if (len_matrix(tab) == 2)
		equals_case_2(exp, env, tab);
	else if (len_matrix(tab) == 1)
	{
		if (ft_strchr(data, '='))
			equals_case_1(exp, env, tab);
		else if (!get_lst_env(*exp, tab[0]))
			ft_lstadd_back(exp, ft_lstnew(ft_strdup(tab[0]), NULL));
	}
	ft_matclear(tab);
}

static void	join_case(char *data, t_list **env, t_list **exp)
{
	char	**tab;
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
	if (!ft_strcmp(tab[0], "_"))
	{
		ft_remove(exp, "_");
		ft_matclear(tab);
		return ;
	}
	if (len_matrix(tab) == 2)
		join_case_1(exp, env, tab);
	ft_matclear(tab);
}

static int	error_checker(char *value, char splited)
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

static void	sorting_or_and_print(t_list **exp, char **data, int index, int bool)
{
	if (bool == 1)
	{
		sort_linked_list(exp);
		if (len_matrix(data) == 1 && !ft_strcmp(data[0], "export"))
			export_printer(exp);
	}
	else
	{
		ft_fprintf(2, "minishell: export: `", data[index],
			"': not a valid identifier\n");
		g_exit_status = 1;
	}
}

void	export_exec(char **data, t_list **env, t_list **exp)
{
	int	i;

	i = 0;
	g_exit_status = 0;
	sorting_or_and_print(exp, data, i, 1);
	while (data[++i])
	{
		if (ft_strnstr(data[i], "+=", ft_strlen(data[i])))
		{
			if (!error_checker(data[i], '+'))
				sorting_or_and_print(exp, data, i, 0);
			else
				join_case(data[i], env, exp);
		}
		else
		{
			if (!error_checker(data[i], '='))
				sorting_or_and_print(exp, data, i, 0);
			else
				equals_case(data[i], env, exp);
		}
	}
}
