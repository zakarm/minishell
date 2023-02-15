/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_lexer_file.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ael-mouz <ael-mouz@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/02/14 19:58:18 by ael-mouz          #+#    #+#             */
/*   Updated: 2023/02/14 20:00:22 by ael-mouz         ###   ########.fr       */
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
			if ((*tokens)->next && !ft_strcmp((*tokens)->key, "<SPACE>"))
			{
				*tokens = (*tokens)->next;
				free((*tokens)->key);
				(*tokens)->key = ft_strdup("<FILE>");
			}
			else if ((*tokens)->next && (*tokens)->next->next)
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
