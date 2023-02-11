/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_lexer.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zmrabet <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/02/08 11:32:30 by zmrabet           #+#    #+#             */
/*   Updated: 2023/02/11 22:25:20 by zmrabet          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

void	ft_lexer(t_list **tokens_lst, char *token)
{
	if (!ft_strcmp(token, "<"))
		ft_lstadd_back(tokens_lst, ft_lstnew(ft_strdup("<IN-REDIR>"),
				ft_strdup(token)));
	else if (!ft_strcmp(token, ">"))
		ft_lstadd_back(tokens_lst, ft_lstnew(ft_strdup("<OUT-REDIR>"),
				ft_strdup(token)));
	else if (!ft_strcmp(token, "|"))
		ft_lstadd_back(tokens_lst, ft_lstnew(ft_strdup("<PIPE>"),
				ft_strdup(token)));
	else if (!ft_strcmp(token, "<<"))
		ft_lstadd_back(tokens_lst, ft_lstnew(ft_strdup("<HERDOC>"),
				ft_strdup(token)));
	else if (!ft_strcmp(token, ">>"))
		ft_lstadd_back(tokens_lst, ft_lstnew(ft_strdup("<APPEND>"),
				ft_strdup(token)));
	else if (token[0] == '$')
		ft_lstadd_back(tokens_lst, ft_lstnew(ft_strdup("<VARIABLE>"),
				ft_strdup(token)));
	else if (token[0] == '\"')
		ft_lstadd_back(tokens_lst, ft_lstnew(ft_strdup("<DOUBLE-Q>"),
				ft_strdup(token)));
	else if (token[0] == '\'')
		ft_lstadd_back(tokens_lst, ft_lstnew(ft_strdup("<SINGLE-Q>"),
				ft_strdup(token)));
	else if (token[0] == ' ')
		ft_lstadd_back(tokens_lst, ft_lstnew(ft_strdup("<SPACE>"),
				ft_strdup(token)));
	else if (token[0] == '-')
		ft_lstadd_back(tokens_lst, ft_lstnew(ft_strdup("<FLAG>"),
				ft_strdup(token)));
	else
		ft_lstadd_back(tokens_lst, ft_lstnew(ft_strdup("<COMMAND>"),
				ft_strdup(token)));
}
