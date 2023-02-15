/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_error_checker_utils_2.c                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ael-mouz <ael-mouz@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/02/11 22:08:20 by zmrabet           #+#    #+#             */
/*   Updated: 2023/02/15 18:44:02 by ael-mouz         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int	redir_in_error(t_list *next, t_list *prev)
{
	if (!next && !prev)
		return (printf("minishell: parse error near `newline`\n"),
			0);
	space_test(&next, &prev);
	if (!next)
		return (printf("minishell: parse error near `newline`\n"),
			0);
	if (next)
	{
		if (!ft_strcmp(next->key, "<APPEND>") || !ft_strcmp(next->key,
				"<HERDOC>"))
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

int	redir_out_error(t_list *next, t_list *prev)
{
	if (!next && !prev)
		return (printf("minishell: parse error near `newline`\n"),
			0);
	space_test(&next, &prev);
	if (!next)
		return (printf("minishell: parse error near `newline`\n"),
			0);
	if (next)
	{
		if (!ft_strcmp(next->key, "<APPEND>") || !ft_strcmp(next->key,
				"<HERDOC>")|| !ft_strcmp(next->key,"<OUT-REDIR>"))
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
	if (!next && !prev)
		return (printf("minishell: parse error near `newline`\n"),
			0);
	space_test(&next, &prev);
	if (!next)
		return (printf("minishell: parse error near `newline`\n"),
			0);
	if (next)
	{
		if (!ft_strcmp(next->key, "<PIPE>") || !ft_strcmp(next->key, "<PIPE>"))
			return (error_printer(next->key), 0);
	}
	if (prev)
	{
		if (!ft_strcmp(prev->key, "<PIPE>") || !ft_strcmp(prev->key, "<PIPE>"))
			return (error_printer(prev->key), 0);
	}
	return (1);
}

int	herdoc_error(t_list *next, t_list *prev)
{
	if (!next && !prev)
		return (printf("minishell: parse error near `newline`\n"),
			0);
	space_test(&next, &prev);
	if (!next)
		return (printf("minishell: parse error near `newline`\n"),
			0);
	if (next)
	{
		if (!ft_strcmp(next->key, "<IN-REDIR>") || !ft_strcmp(next->key,
				"<OUT-REDIR>"))
			return (error_printer(next->key), 0);
	}
	if (prev)
	{
		if (!ft_strcmp(prev->key, "<IN-REDIR>") || !ft_strcmp(prev->key,
				"<OUT-REDIR>"))
			return (error_printer(prev->key), 0);
	}
	return (1);
}

int	append_error(t_list *next, t_list *prev)
{
	if (!next && !prev)
		return (printf("minishell: parse error near `newline`\n"),
			0);
	space_test(&next, &prev);
	if (!next)
		return (printf("minishell: parse error near `newline`\n"),
			0);
	if (next)
	{
		if (!ft_strcmp(next->key, "<IN-REDIR>") || !ft_strcmp(next->key,
				"<OUT-REDIR>"))
			return (error_printer(next->key), 0);
	}
	if (prev)
	{
		if (!ft_strcmp(prev->key, "<IN-REDIR>") || !ft_strcmp(prev->key,
				"<OUT-REDIR>"))
			return (error_printer(prev->key), 0);
	}
	return (1);
}
