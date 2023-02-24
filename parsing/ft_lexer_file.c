/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_lexer_file.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ael-mouz <ael-mouz@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/02/14 19:58:18 by ael-mouz          #+#    #+#             */
/*   Updated: 2023/02/24 13:43:14 by ael-mouz         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

void	ft_lexer_file(t_list **tokens, char *key, char *new)
{
	t_list	*list;

	list = *tokens;
	while (*tokens)
	{
		if (!ft_strcmp((*tokens)->key, key))
		{
			if ((*tokens)->next && ft_strcmp((*tokens)->next->key, "<SPACE>"))
			{
				*tokens = (*tokens)->next;
				free((*tokens)->key);
				(*tokens)->key = ft_strdup(new);
			}
			else if ((*tokens)->next && (*tokens)->next->next
				&& !ft_strcmp((*tokens)->next->key, "<SPACE>"))
			{
				*tokens = (*tokens)->next->next;
				free((*tokens)->key);
				(*tokens)->key = ft_strdup(new);
			}
		}
		*tokens = (*tokens)->next;
	}
	*tokens = list;
}
