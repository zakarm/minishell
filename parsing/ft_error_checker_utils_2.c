/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_error_checker_utils_2.c                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zmrabet <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/02/11 22:08:20 by zmrabet           #+#    #+#             */
/*   Updated: 2023/03/08 23:37:56 by zmrabet          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

int	redir_in_out_error(t_list *next, t_list *prev, char *redir_test,
		char *not_this)
{
	if (!next && !prev)
		return (ft_putstr_fd("minishell: parse error near `\\n`\n", 2), 0);
	space_test(&next, &prev);
	if (!next)
		return (ft_putstr_fd("minishell: parse error near `\\n`\n", 2), 0);
	if (next)
	{
		if (!ft_strcmp(next->key, "<APPEND>") || !ft_strcmp(next->key,
				"<HERDOC>") || !ft_strcmp(next->key, redir_test)
			|| !ft_strcmp(next->key, not_this) || !ft_strcmp(next->key,
				"<PIPE>"))
			return (error_printer(next->key), 0);
	}
	if (prev)
	{
		if (!ft_strcmp(prev->key, "<APPEND>") || !ft_strcmp(prev->key,
				"<HERDOC>"))
			return (error_printer(prev->key), 0);
	}
	return (1);
}

int	pipe_error(t_list *next, t_list *prev)
{
	space_test(&next, &prev);
	if (!next || !prev)
		return (ft_putstr_fd("minishell: parse error near `|`\n", 2), 0);
	if (!next)
		return (ft_putstr_fd("minishell: parse error near `|`\n", 2), 0);
	if (next)
	{
		if (!ft_strcmp(next->key, "<PIPE>"))
			return (error_printer(next->key), 0);
	}
	if (prev)
	{
		if (!ft_strcmp(prev->key, "<PIPE>"))
			return (error_printer(prev->key), 0);
	}
	return (1);
}

int	herdoc_error(t_list *next, t_list *prev)
{
	if (!next && !prev)
		return (ft_putstr_fd("minishell: parse error near `\\n`\n", 2), 0);
	space_test(&next, &prev);
	if (!next)
		return (ft_putstr_fd("minishell: parse error near `\\n`\n", 2), 0);
	if (next)
	{
		if (!ft_strcmp(next->key, "<IN-REDIR>") || !ft_strcmp(next->key,
				"<OUT-REDIR>") || !ft_strcmp(next->key, "<HERDOC>")
			|| !ft_strcmp(next->key, "<APPEND>") || !ft_strcmp(next->key,
				"<PIPE>"))
			return (error_printer(next->key), 0);
	}
	if (prev)
	{
		if (!ft_strcmp(prev->key, "<IN-REDIR>") || !ft_strcmp(prev->key,
				"<OUT-REDIR>") || !ft_strcmp(prev->key, "<HERDOC>")
			|| !ft_strcmp(prev->key, "<APPEND>"))
			return (error_printer(prev->key), 0);
	}
	return (1);
}

int	append_error(t_list *next, t_list *prev)
{
	if (!next && !prev)
		return (ft_putstr_fd("minishell: parse error near `\\n`\n", 2), 0);
	space_test(&next, &prev);
	if (!next)
		return (ft_putstr_fd("minishell: parse error near `\\n`\n", 2), 0);
	if (next)
	{
		if (!ft_strcmp(next->key, "<IN-REDIR>") || !ft_strcmp(next->key,
				"<OUT-REDIR>") || !ft_strcmp(next->key, "<HEREDOC>")
			|| !ft_strcmp(next->key, "<APPEND>"))
			return (error_printer(next->key), 0);
	}
	if (prev)
	{
		if (!ft_strcmp(prev->key, "<IN-REDIR>") || !ft_strcmp(prev->key,
				"<OUT-REDIR>") || !ft_strcmp(prev->key, "<HEREDOC>"))
			return (error_printer(prev->key), 0);
	}
	return (1);
}
