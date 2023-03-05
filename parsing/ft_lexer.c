/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_lexer.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ael-mouz <ael-mouz@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/02/08 11:32:30 by zmrabet           #+#    #+#             */
/*   Updated: 2023/03/05 01:31:05 by ael-mouz         ###   ########.fr       */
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

void	ft_lexer_file_(t_list **tokens, char *new)
{
	if ((*tokens)->next && ft_strcmp((*tokens)->next->key, "<SPACE>")
		&& ft_strcmp((*tokens)->next->key, "<PIPE>"))
	{
		*tokens = (*tokens)->next;
		free((*tokens)->key);
		(*tokens)->key = ft_strdup(new);
	}
	else if ((*tokens)->next && (*tokens)->next->next
			&& !ft_strcmp((*tokens)->next->key, "<SPACE>")
			&& ft_strcmp((*tokens)->next->next->key, "<PIPE>"))
	{
		*tokens = (*tokens)->next->next;
		free((*tokens)->key);
		(*tokens)->key = ft_strdup(new);
	}
}

void	ft_lexer_file(t_list **tokens, char *key, char *new)
{
	t_list	*list;

	list = *tokens;
	while (*tokens)
	{
		if (!ft_strcmp((*tokens)->key, key))
		{
			ft_lexer_file_(tokens, new);
			// if ((*tokens)->next && ft_strcmp((*tokens)->next->key, "<SPACE>")
			// 	&& ft_strcmp((*tokens)->next->key, "<PIPE>"))
			// {
			// 	*tokens = (*tokens)->next;
			// 	free((*tokens)->key);
			// 	(*tokens)->key = ft_strdup(new);
			// }
			// else if ((*tokens)->next && (*tokens)->next->next
			// 		&& !ft_strcmp((*tokens)->next->key, "<SPACE>")
			// 		&& ft_strcmp((*tokens)->next->next->key, "<PIPE>"))
			// {
			// 	*tokens = (*tokens)->next->next;
			// 	free((*tokens)->key);
			// 	(*tokens)->key = ft_strdup(new);
			// }
		}
		*tokens = (*tokens)->next;
	}
	*tokens = list;
}

void	ft_delimeter_expend(t_list **tokens)
{
	t_list	*list;
	char	*trim;

	list = *tokens;
	trim = NULL;
	while (*tokens)
	{
		if (!ft_strcmp((*tokens)->key, "<DELIMITER>"))
		{
			if ((*tokens)->value[0] == '\'' || (*tokens)->value[0] == '\"')
			{
				if ((*tokens)->value[0] == '\'')
					trim = ft_strtrim((*tokens)->value, "\'");
				else if ((*tokens)->value[0] == '\"')
					trim = ft_strtrim((*tokens)->value, "\"");
				free((*tokens)->key);
				free((*tokens)->value);
				(*tokens)->key = ft_strdup("<DELIMITER-E>");
				(*tokens)->value = trim;
			}
		}
		*tokens = (*tokens)->next;
	}
	*tokens = list;
}
