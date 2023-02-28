/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_export_exec.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zmrabet <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/02/13 13:06:34 by zmrabet           #+#    #+#             */
/*   Updated: 2023/02/28 15:59:40 by zmrabet          ###   ########.fr       */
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

void	equals_case(char *data, t_list **env, t_list **exp)
{
	char	**tab;
	int		len_tab;

	tab = NULL;
	tab = ft_split(data, '=');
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
		if (ft_strchr(data, '='))
		{
			if (!get_value_env(*env, tab[0]))
			{
				ft_lstadd_back(exp, ft_lstnew(ft_strdup(tab[0]),
						ft_strdup("")));
				ft_lstadd_back(env, ft_lstnew(ft_strdup(tab[0]), NULL));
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
}

void	join_case(char *data, t_list **env, t_list **exp)
{
	char	**tab;
	int		len_tab;
	char	*trim;

	tab = NULL;
	tab = ft_split(data, '+');
	if (!tab)
		return ;
	len_tab = len_matrix(tab);
	if (len_matrix(tab) == 2)
	{
		trim = ft_strtrim(tab[1], "=");
		if (!get_value_env(*env, tab[0]))
		{
			ft_lstadd_back(env, ft_lstnew(ft_strdup(tab[0]),
					ft_strdup(trim)));
			ft_lstadd_back(exp, ft_lstnew(ft_strdup(tab[0]),
					ft_strdup(trim)));
			printf("1\n");
		}
		else if (get_value_env(*env, tab[0]))
		{
			set_env(env, tab[0], ft_strjoin(ft_strdup(get_value_env(*env,
							tab[0])), trim));
			set_env(exp, tab[0], ft_strjoin(ft_strdup(get_value_env(*exp,
							tab[0])), trim));
			printf("2\n");
		}
		free(trim);
	}
	else if (len_matrix(tab) == 1)
	{
		if (ft_strchr(data, '='))
		{
			if (!get_value_env(*env, tab[0]))
			{
				ft_lstadd_back(exp, ft_lstnew(ft_strdup(tab[0]),
						ft_strdup("")));
				ft_lstadd_back(env, ft_lstnew(ft_strdup(tab[0]), NULL));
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
}

int	error_checker(char *value, char splited)
{
	int		j;
	char	**data;

	if (value[0] == splited)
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
	ft_matclear(data);
	return (1);
}

void	export_exec(char **data, t_list **env, t_list **exp)
{
	int	i;

	i = 1;
	sort_linked_list(exp);
	if (len_matrix(data) == 1 && !ft_strcmp(data[0], "export"))
		export_printer(exp);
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
		else if (ft_strchr(data[i], '='))
		{
			if (!error_checker(data[i], '='))
			{
				printf("minishell: not a valid identifier\n");
				break ;
			}
			equals_case(data[i], env, exp);
		}
		else
		{
			printf("minishell: not a valid identifier\n");
			break ;
		}
		i++;
	}
}
