/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_error_checker.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zmrabet <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/02/10 09:00:53 by zmrabet           #+#    #+#             */
/*   Updated: 2023/03/05 04:00:39 by zmrabet          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

int	g_exit_status;

static int	redirections(t_list *lst)
{
	if (!ft_strcmp(lst->key, "<IN-REDIR>"))
	{
		if (!redir_in_out_error(lst->next, lst->prev, "<IN-REDIR>", ""))
			return (0);
	}
	if (!ft_strcmp(lst->key, "<OUT-REDIR>"))
	{
		if (!redir_in_out_error(lst->next, lst->prev, "<OUT-REDIR>",
				"<IN-REDIR>"))
			return (0);
	}
	return (1);
}

static int	herdoc_append(t_list *lst)
{
	if (!ft_strcmp(lst->key, "<HERDOC>"))
	{
		if (!herdoc_error(lst->next, lst->prev))
			return (0);
	}
	if (!ft_strcmp(lst->key, "<APPEND>"))
	{
		if (!append_error(lst->next, lst->prev))
			return (0);
	}
	return (1);
}

static int	single_double_pipe(t_list *lst)
{
	if (!ft_strcmp(lst->key, "<DOUBLE-Q>"))
	{
		if (!ft_double_quotes(lst->value))
		{
			error_printer(lst->key);
			return (0);
		}
	}
	if (!ft_strcmp(lst->key, "<SINGLE-Q>"))
	{
		if (!ft_single_quotes(lst->value))
		{
			error_printer(lst->key);
			return (0);
		}
	}
	if (!ft_strcmp(lst->key, "<PIPE>"))
	{
		if (!pipe_error(lst->next, lst->prev))
			return (0);
	}
	return (1);
}

int	ft_error_checker(t_list *tokens)
{
	t_list	*lst;

	lst = tokens;
	if (!tokens)
		return (0);
	while (lst)
	{
		if (!redirections(lst) || !herdoc_append(lst)
			|| !single_double_pipe(lst) || special_char_error(lst))
			return (g_exit_status = 258, 0);
		lst = lst->next;
	}
	return (1);
}
