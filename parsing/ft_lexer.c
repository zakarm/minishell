/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_lexer.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ael-mouz <ael-mouz@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/02/08 11:32:30 by zmrabet           #+#    #+#             */
/*   Updated: 2023/02/27 06:01:39 by ael-mouz         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

void	ft_add_in_list(t_list **tokens_lst, char *key, char *token)
{
	ft_lstadd_back(tokens_lst, ft_lstnew(ft_strdup(key), ft_strdup(token)));
}

void	ft_lexer(t_list **tokens_lst, char *token)
{
	if (!ft_strcmp(token, "<"))
		ft_add_in_list(tokens_lst, "<IN-REDIR>", token);
	else if (!ft_strcmp(token, ">"))
		ft_add_in_list(tokens_lst, "<OUT-REDIR>", token);
	else if (!ft_strcmp(token, "|"))
		ft_add_in_list(tokens_lst, "<PIPE>", token);
	else if (!ft_strcmp(token, "<<"))
		ft_add_in_list(tokens_lst, "<HERDOC>", token);
	else if (!ft_strcmp(token, ">>"))
		ft_add_in_list(tokens_lst, "<APPEND>", token);
	else if (token[0] == '$')
		ft_add_in_list(tokens_lst, "<VARIABLE>", token);
	else if (token[0] == '\"')
		ft_add_in_list(tokens_lst, "<DOUBLE-Q>", token);
	else if (token[0] == '\'')
		ft_add_in_list(tokens_lst, "<SINGLE-Q>", token);
	else if (token[0] == ' ')
		ft_add_in_list(tokens_lst, "<SPACE>", token);
	else if (token[0] == '-')
		ft_add_in_list(tokens_lst, "<FLAG>", token);
	else
		ft_add_in_list(tokens_lst, "<COMMAND>", token);
}
