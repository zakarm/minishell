/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_lexer.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ael-mouz <ael-mouz@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/02/08 11:32:30 by zmrabet           #+#    #+#             */
/*   Updated: 2023/02/10 18:00:03 by ael-mouz         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

// void ft_lexer(t_list **tokens_lst, char *token)
// {
// 	if (!ft_strcmp(token, "<") || !ft_strcmp(token, ">"))
// 		ft_lstadd_back(tokens_lst, ft_lstnew("<REDIRECTION>",
// ft_strdup(token)));
// 	else if (!ft_strcmp(token, "|"))
// 		ft_lstadd_back(tokens_lst, ft_lstnew("<PIPELINE>", ft_strdup(token)));
// 	else if (!ft_strcmp(token, "<") || !ft_strcmp(token, ">") ||
// 		!ft_strcmp(token, "<<") || !ft_strcmp(token, ">>"))
// 		ft_lstadd_back(tokens_lst, ft_lstnew("<REDIRECTION>",
// ft_strdup(token)));
// 	else if (!ft_strcmp(token, "ls") || !ft_strcmp(token, "exit") ||
// 			!ft_strcmp(token, "pwd") || !ft_strcmp(token, "echo") ||
// 			!ft_strcmp(token, "ls") ||!ft_strcmp(token, "export") ||
// 			!ft_strcmp(token, "env") || !ft_strcmp(token, "unset"))
// 		ft_lstadd_back(tokens_lst, ft_lstnew("<COMMAND>", ft_strdup(token)));
// 	else if (token[0] == '$')
// 		ft_lstadd_back(tokens_lst, ft_lstnew("<ENV_VARIABLE>",
// ft_strdup(token)));
// 	else if (token[0] == '\"' || token[0] == '\'')
// 		ft_lstadd_back(tokens_lst, ft_lstnew("<WORD>", ft_strdup(token)));
// 	else if (token[0] == ' ')
// 		ft_lstadd_back(tokens_lst, ft_lstnew("<SPACE>", ft_strdup(token)));
// 	else if (token[0] == '-')
// 		ft_lstadd_back(tokens_lst, ft_lstnew("<FLAG>", ft_strdup(token)));
// 	else
// 		ft_lstadd_back(tokens_lst, ft_lstnew("<COMMAND>", ft_strdup(token)));
// }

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