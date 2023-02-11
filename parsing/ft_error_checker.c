/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_error_checker.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zmrabet <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/02/10 09:00:53 by zmrabet           #+#    #+#             */
/*   Updated: 2023/02/11 22:01:08 by zmrabet          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

static void error_printer(char *data)
{
	if (!ft_strcmp(data,"<APPEND>"))
		printf("minishell: syntax error near unexpected token `>>`\n");
	else if (!ft_strcmp(data,"<HERDOC>"))
		printf("minishell: syntax error near unexpected token `<<`\n");
	else if (!ft_strcmp(data,"<PIPE>"))
		printf("minishell: syntax error near unexpected token `|`\n");
	else if (!ft_strcmp(data,"<IN-REDIR>"))
		printf("minishell: syntax error near unexpected token `<`\n");
	else if (!ft_strcmp(data,"<OUT-REDIR>"))
		printf("minishell: syntax error near unexpected token `>`\n");
	else if (!ft_strcmp(data,"<DOUBLE-Q>"))
		printf("minishell: syntax error double quotes\n");
	else if (!ft_strcmp(data,"<SINGLE-Q>"))
		printf("minishell: syntax error single quotes\n");
		
}

static void space_test(t_list **next, t_list **prev)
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

static int	redir_in_error(t_list *next, t_list *prev)
{
	
	if (!next && !prev)
		return (printf("minishell: syntax error near unexpected token `newline`\n"),
			0);
	space_test(&next, &prev);
	if (!next)
		return (printf("minishell: syntax error near unexpected token `newline`\n"),
			0);
	if (next)
	{
		if (!ft_strcmp(next->key, "<APPEND>") || !ft_strcmp(next->key,
				"<HERDOC>"))
			return (error_printer(next->key),0);
	}
	if (prev)
	{
		if (!ft_strcmp(prev->key, "<APPEND>") || !ft_strcmp(prev->key,
				"<HERDOC>"))
			return (error_printer(prev->key),0);
	}
	return (1);
}

static int	redir_out_error(t_list *next, t_list *prev)
{
	
	if (!next && !prev)
		return (printf("minishell: syntax error near unexpected token `newline`\n"),
			0);
	space_test(&next, &prev);
	if (!next)
		return (printf("minishell: syntax error near unexpected token `newline`\n"),
			0);
	if (next)
	{
		if (!ft_strcmp(next->key, "<APPEND>") || !ft_strcmp(next->key,
				"<HERDOC>"))
			return (error_printer(next->key),0);
	}
	if (prev)
	{
		if (!ft_strcmp(prev->key, "<APPEND>") || !ft_strcmp(prev->key,
				"<HERDOC>"))
			return (error_printer(prev->key),0);
	}
	return (1);
}

static int	pipe_error(t_list *next, t_list *prev)
{
	
	if (!next && !prev)
		return (printf("minishell: syntax error near unexpected token `newline`\n"),
			0);
	space_test(&next, &prev);
	if (!next)
		return (printf("minishell: syntax error near unexpected token `newline`\n"),
			0);
	if (next)
	{
		if (!ft_strcmp(next->key, "<PIPE>") || !ft_strcmp(next->key,
				"<PIPE>"))
			return (error_printer(next->key),0);
	}
	if (prev)
	{
		if (!ft_strcmp(prev->key, "<PIPE>") || !ft_strcmp(prev->key,
				"<PIPE>"))
			return (error_printer(prev->key),0);
	}
	return (1);
}

static int	herdoc_error(t_list *next, t_list *prev)
{
	
	if (!next && !prev)
		return (printf("minishell: syntax error near unexpected token `newline`\n"),
			0);
	space_test(&next, &prev);
	if (!next)
		return (printf("minishell: syntax error near unexpected token `newline`\n"),
			0);
	if (next)
	{
		if (!ft_strcmp(next->key, "<IN-REDIR>") || !ft_strcmp(next->key,
				"<OUT-REDIR>"))
			return (error_printer(next->key),0);
	}
	if (prev)
	{
		if (!ft_strcmp(prev->key, "<IN-REDIR>") || !ft_strcmp(prev->key,
				"<OUT-REDIR>"))
			return (error_printer(prev->key),0);
	}
	return (1);
}

static int	append_error(t_list *next, t_list *prev)
{
	
	if (!next && !prev)
		return (printf("minishell: syntax error near unexpected token `newline`\n"),
			0);
	space_test(&next, &prev);
	if (!next)
		return (printf("minishell: syntax error near unexpected token `newline`\n"),
			0);
	if (next)
	{
		if (!ft_strcmp(next->key, "<IN-REDIR>") || !ft_strcmp(next->key,
				"<OUT-REDIR>"))
			return (error_printer(next->key),0);
	}
	if (prev)
	{
		if (!ft_strcmp(prev->key, "<IN-REDIR>") || !ft_strcmp(prev->key,
				"<OUT-REDIR>"))
			return (error_printer(prev->key),0);
	}
	return (1);
}


int	ft_error_checker(t_list *tokens)
{
	t_list *lst;

	lst = tokens;
	if (!tokens)
		return (0);
	while (lst)
	{
		if (!ft_strcmp(lst->key, "<IN-REDIR>"))
		{
			if (!redir_in_error(lst->next, lst->prev))
				return (0);
		}
		if (!ft_strcmp(lst->key, "<OUT-REDIR>"))
		{
			if (!redir_out_error(lst->next, lst->prev))
				return (0);
		}
		if (!ft_strcmp(lst->key, "<PIPE>"))
		{
			if (!pipe_error(lst->next, lst->prev))
				return (0);
		}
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
		lst = lst->next;
	}
	return (1);
}