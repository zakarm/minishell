/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_error_checker_utils.c                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zmrabet <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/02/11 19:42:08 by zmrabet           #+#    #+#             */
/*   Updated: 2023/03/08 23:29:49 by zmrabet          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

int	ft_double_quotes(char *s)
{
	int	i;
	int	count;

	i = 0;
	count = 0;
	while (s[i])
	{
		if (s[i] == '\"')
			count++;
		i++;
	}
	if (count == 2)
		return (1);
	return (0);
}

int	ft_single_quotes(char *s)
{
	int	i;
	int	count;

	i = 0;
	count = 0;
	while (s[i])
	{
		if (s[i] == '\'')
			count++;
		i++;
	}
	if (count == 2)
		return (1);
	return (0);
}

int	special_char_error(t_list *lst)
{
	if (ft_strcmp(lst->key, "<FORBIDDEN>"))
		return (0);
	return (1);
}

void	error_printer(char *data)
{
	if (!ft_strcmp(data, "<APPEND>"))
		ft_putstr_fd("minishell: parse error near `>>`\n", 2);
	else if (!ft_strcmp(data, "<HERDOC>"))
		ft_putstr_fd("minishell: parse error near `<<`\n", 2);
	else if (!ft_strcmp(data, "<PIPE>"))
		ft_putstr_fd("minishell: parse error near `|`\n", 2);
	else if (!ft_strcmp(data, "<IN-REDIR>"))
		ft_putstr_fd("minishell: parse error near `<`\n", 2);
	else if (!ft_strcmp(data, "<OUT-REDIR>"))
		ft_putstr_fd("minishell: parse error near `>`\n", 2);
	else if (!ft_strcmp(data, "<DOUBLE-Q>"))
		ft_putstr_fd("minishell: syntax error double quotes\n", 2);
	else if (!ft_strcmp(data, "<SINGLE-Q>"))
		ft_putstr_fd("minishell: syntax error single quotes\n", 2);
}

void	space_test(t_list **next, t_list **prev)
{
	if (*next)
	{
		if (!ft_strcmp((*next)->key, "<SPACE>"))
			*next = (*next)->next;
	}
	if (*prev)
	{
		if (!ft_strcmp((*prev)->key, "<SPACE>"))
			*prev = (*prev)->prev;
	}
}
