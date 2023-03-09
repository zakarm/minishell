/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_unset_exec.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zmrabet <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/03/02 16:17:06 by zmrabet           #+#    #+#             */
/*   Updated: 2023/03/08 23:38:06 by zmrabet          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

static int	error_checker_unset(char **data)
{
	int	j;
	int	i;

	i = 1;
	if (data && data[i])
	{
		if ((data[i][0] < 'a' || data[i][0] > 'z') && (data[i][0] < 'A'
				|| data[i][0] > 'Z') && data[i][0] != '_')
			return (0);
		j = 1;
		while (data[i][j])
		{
			if ((data[i][j] < '0' || data[i][j] > '9') && (data[i][j] < 'a'
					|| data[i][j] > 'z') && (data[i][j] < 'A'
					|| data[i][j] > 'Z') && data[i][j] != '_')
				return (0);
			j++;
		}
	}
	return (1);
}

void	ft_unset_exec(char **data, t_list **env, t_list **exp)
{
	int		i;
	t_list	*lst;

	i = 1;
	g_exit_status = 0;
	if (!error_checker_unset(data))
	{
		ft_putstr_fd("minishell: not a valid identifier\n", 2);
		g_exit_status = 1;
		return ;
	}
	while (data[i])
	{
		if (ft_strcmp(data[i], "_"))
		{
			lst = get_lst_env(*env, data[i]);
			if (lst)
				ft_remove_node(env, lst);
		}
		lst = get_lst_env(*exp, data[i]);
		if (lst)
			ft_remove_node(exp, lst);
		i++;
	}
}
