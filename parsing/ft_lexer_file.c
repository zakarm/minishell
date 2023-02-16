/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_lexer_file.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ael-mouz <ael-mouz@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/02/14 19:58:18 by ael-mouz          #+#    #+#             */
/*   Updated: 2023/02/15 20:47:51 by ael-mouz         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

void	ft_lexer_file(t_list **tokens)
{
	t_list	*list;

	list = *tokens;
	while (*tokens)
	{
		if (!ft_strcmp((*tokens)->key, "<IN-REDIR>")
			|| !ft_strcmp((*tokens)->key, "<OUT-REDIR>")
			|| !ft_strcmp((*tokens)->key, "<APPEND>"))
		{
			if ((*tokens)->next && ft_strcmp((*tokens)->next->key, "<SPACE>"))
			{
				*tokens = (*tokens)->next;
				free((*tokens)->key);
				(*tokens)->key = ft_strdup("<FILE>");
			}
			else if ((*tokens)->next && (*tokens)->next->next
					&& !ft_strcmp((*tokens)->next->key, "<SPACE>"))
			{
				*tokens = (*tokens)->next->next;
				free((*tokens)->key);
				(*tokens)->key = ft_strdup("<FILE>");
			}
		}
		*tokens = (*tokens)->next;
	}
	*tokens = list;
}

void	ft_lexer_delimiter(t_list **tokens)
{
	t_list	*list;

	list = *tokens;
	while (*tokens)
	{
		if (!ft_strcmp((*tokens)->key, "<HERDOC>"))
		{
			if ((*tokens)->next && ft_strcmp((*tokens)->next->key, "<SPACE>"))
			{
				*tokens = (*tokens)->next;
				free((*tokens)->key);
				(*tokens)->key = ft_strdup("<DELIMITER>");
			}
			else if ((*tokens)->next && (*tokens)->next->next
					&& !ft_strcmp((*tokens)->next->key, "<SPACE>"))
			{
				*tokens = (*tokens)->next->next;
				free((*tokens)->key);
				(*tokens)->key = ft_strdup("<DELIMITER>");
			}
		}
		*tokens = (*tokens)->next;
	}
	*tokens = list;
}
