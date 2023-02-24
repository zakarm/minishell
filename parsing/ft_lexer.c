/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_lexer.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ael-mouz <ael-mouz@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/02/08 11:32:30 by zmrabet           #+#    #+#             */
/*   Updated: 2023/02/24 13:43:14 by ael-mouz         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

void	ft_add_in_list(t_list **tokens_lst, char *token, char *key)
{
	ft_lstadd_back(tokens_lst, ft_lstnew(ft_strdup(key), ft_strdup(token)));
}

void	ft_lexer(t_list **tokens_lst, char *token)
{
	if (!ft_strcmp(token, "<"))
		ft_add_in_list(tokens_lst, token, "<IN-REDIR>");
	else if (!ft_strcmp(token, ">"))
		ft_add_in_list(tokens_lst, token, "<OUT-REDIR>");
	else if (!ft_strcmp(token, "|"))
		ft_add_in_list(tokens_lst, token, "<PIPE>");
	else if (!ft_strcmp(token, "<<"))
		ft_add_in_list(tokens_lst, token, "<HERDOC>");
	else if (!ft_strcmp(token, ">>"))
		ft_add_in_list(tokens_lst, token, "<APPEND>");
	else if (token[0] == '$')
		ft_add_in_list(tokens_lst, token, "<VARIABLE>");
	else if (token[0] == '\"')
		ft_add_in_list(tokens_lst, token, "<DOUBLE-Q>");
	else if (token[0] == '\'')
		ft_add_in_list(tokens_lst, token, "<SINGLE-Q>");
	else if (token[0] == ' ')
		ft_add_in_list(tokens_lst, token, "<SPACE>");
	else if (token[0] == '-')
		ft_add_in_list(tokens_lst, token, "<FLAG>");
	else
		ft_add_in_list(tokens_lst, token, "<COMMAND>");
}
