/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_tokenizer_utils.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ael-mouz <ael-mouz@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/02/07 12:27:58 by ael-mouz          #+#    #+#             */
/*   Updated: 2023/02/09 15:27:53 by ael-mouz         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

char	*ft_white_space(char *str, int *i)
{
	char	*buf;
	int		l;

	buf = NULL;
	l = *i;
	while (str[*i] == ' ' || str[*i] == '\t' || str[*i] == '\n')
		(*i)++;
	buf = ft_substr(str, l, (*i) - l);
	return (buf);
}

char	*ft_word(char *str, int *i, char d)
{
	char	*buf;
	int		l;

	buf = NULL;
	l = *i;
	(*i)++;
	if (d == '(')
		d = ')';
	while (str[*i] && str[*i] != d)
		(*i)++;
	(*i)++;
	buf = ft_substr(str, l, (*i) - l);
	return (buf);
}

char	*ft_word_(char *str, int *i)
{
	char	*buf;
	int		l;

	buf = NULL;
	l = *i;
	(*i)++;
	while (str[*i] && str[*i] != ' ' && str[*i] != '\t' && str[*i] != '\n'
		&& str[*i] != '|' && str[*i] != '>' && str[*i] != '$' && str[*i] != '<'
		&& str[*i] != '\'' && str[*i] != '\"' && str[*i] != '('
		&& str[*i] != '&')
		(*i)++;
	buf = ft_substr(str, l, (*i) - l);
	return (buf);
}

char	*ft_special_char(char *str, int *i)
{
	char	*buf;

	buf = NULL;
	if (str[*i] && str[*i + 1] && str[*i] == '<' && str[*i + 1] == '<')
		buf = ft_strdup("<<");
	else if (str[*i] && str[*i + 1] && str[*i] == '>' && str[*i + 1] == '>')
		buf = ft_strdup(">>");
	else if (str[*i] && str[*i + 1] && str[*i] == '|' && str[*i + 1] == '|')
		buf = ft_strdup("||");
	else if (str[*i] && str[*i + 1] && str[*i] == '&' && str[*i + 1] == '&')
		buf = ft_strdup("&&");
	if (buf)
		(*i) = (*i) + 2;
	else
	{
		if (str[*i] == '>')
			buf = ft_strdup(">");
		else if (str[*i] == '|')
			buf = ft_strdup("|");
		else if (str[*i] == '<')
			buf = ft_strdup("<");
		if (buf)
			(*i)++;
	}
	return (buf);
}

char	*ft_delimiter(char *str, int *i)
{
	char *buf;

	buf = NULL;
	if (str[*i] == '\"')
		buf = ft_word(str, i, str[*i]);
	else if (str[*i] == '\'')
		buf = ft_word(str, i, str[*i]);
	else if (str[*i] == '(')
		buf = ft_word(str, i, str[*i]);
	else if (str[*i] == ' ' || str[*i] == '\t' || str[*i] == '\n')
		buf = ft_white_space(str, i);
	else if (str[*i] == '$')
		buf = ft_word_(str, i);
	else if (str[*i] == '-')
		buf = ft_word_(str, i);
	else
		buf = ft_word_(str, i);
	return (buf);
}