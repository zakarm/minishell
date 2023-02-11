/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_error_checker.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zmrabet <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/02/10 09:00:53 by zmrabet           #+#    #+#             */
/*   Updated: 2023/02/11 16:41:22 by zmrabet          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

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
		return (printf("bash: syntax error near unexpected token `newline`\n"),
			0);
	space_test(&next, &prev);
	if (!next)
		return (printf("bash: syntax error near unexpected token `newline`\n"),
			0);
	if (next)
	{
		if (ft_strcmp(next->key, "<APPEND>") || !ft_strcmp(next->key,
				"<HERDOC>"))
			return (printf("bash: syntax error near unexpected token `newline`\n"),
				0);
	}
	if (prev)
	{
		if (!ft_strcmp(prev->key, "<APPEND>") || !ft_strcmp(prev->key,
				"<HERDOC>"))
			return (printf("bash: syntax error near unexpected token `newline`\n"),
				0);
	}
	return (1);
}

static int	redir_out_error(t_list *next, t_list *prev)
{
	
	if (!next && !prev)
		return (printf("bash: syntax error near unexpected token `newline`\n"),
			0);
	space_test(&next, &prev);
	if (!next)
		return (printf("bash: syntax error near unexpected token `newline`\n"),
			0);
	if (next)
	{
		if (!ft_strcmp(next->key, "<APPEND>") || !ft_strcmp(next->key,
				"<HERDOC>"))
			return (printf("bash: syntax error near unexpected token `newline`\n"),
				0);
	}
	if (prev)
	{
		if (!ft_strcmp(prev->key, "<APPEND>") || !ft_strcmp(prev->key,
				"<HERDOC>"))
			return (printf("bash: syntax error near unexpected token `newline`\n"),
				0);
	}
	return (1);
}

// static int	pipe_error(t_list *next, t_list *prev)
// {
	
// 	if (!next && !prev)
// 		return (printf("bash: syntax error near unexpected token `newline`\n"),
// 			0);
// 	space_test(&next, &prev);
// 	if (!next)
// 		return (printf("bash: syntax error near unexpected token `newline`\n"),
// 			0);
// 	if (next)
// 	{
// 		if (!ft_strcmp(next->key, "<APPEND>") || !ft_strcmp(next->key,
// 				"<HERDOC>"))
// 			return (printf("bash: syntax error near unexpected token `newline`\n"),
// 				0);
// 	}
// 	if (prev)
// 	{
// 		if (!ft_strcmp(prev->key, "<APPEND>") || !ft_strcmp(prev->key,
// 				"<HERDOC>"))
// 			return (printf("bash: syntax error near unexpected token `newline`\n"),
// 				0);
// 	}
// 	return (1);
// }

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
		lst = lst->next;
	}
	return (1);
}