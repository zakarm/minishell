/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_tokenizer_utils.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ael-mouz <ael-mouz@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/02/07 12:27:58 by ael-mouz          #+#    #+#             */
/*   Updated: 2023/03/09 17:16:52 by ael-mouz         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

int	ft_issymbol(char c)
{
	if (c != '\"' && c != '\'' && c != '@' && c != '#' && c != '%' && c != '^'
		&& c != '&' && c != '*' && c != '(' && c != '-' && c != '+' && c != '='
		&& c != '{' && c != '}' && c != '[' && c != ']' && c != ':' && c != ';'
		&& c != '|' && c != '?' && c != '/' && c != '>' && c != '<' && c != '.'
		&& c != ',' && c != '~' && c != '$' && c != '!' && c != '`' && c != ' '
		&& c != '\f' && c != '\t' && c != '\n' && c != '\r' && c != '\v')
		return (1);
	else
		return (0);
}

char	*ft_white_space(char *str, int *i)
{
	char	*buf;
	int		l;

	buf = NULL;
	l = *i;
	while ((str[*i] == ' ' || str[*i] == '\f' || str[*i] == '\t'
			|| str[*i] == '\n' || str[*i] == '\r' || str[*i] == '\v'))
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
	if (str[*i])
		(*i)++;
	while (str[*i] && str[*i] != d)
		(*i)++;
	if (str[*i])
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
	if (str[*i])
		(*i)++;
	while (str[*i] && str[*i] != ' ' && str[*i] != '\f' && str[*i] != '\t'
		&& str[*i] != '\n' && str[*i] != '\r' && str[*i] != '\v'
		&& str[*i] != '|' && str[*i] != '$' && str[*i] != '>' && str[*i] != '<'
		&& str[*i] != '\'' && str[*i] != '\"')
		(*i)++;
	buf = ft_substr(str, l, (*i) - l);
	return (buf);
}

char	*ft_variable(char *str, int *i)
{
	char	*buf;
	int		l;

	buf = NULL;
	l = *i;
	if (str[*i])
		(*i)++;
	if (str[*i] && str[*i] != ' ' && str[*i] != '\f' && str[*i] != '\t'
		&& str[*i] != '\n' && str[*i] != '\r' && str[*i] != '\v'
		&& str[*i] != '$' && str[*i] != '\"' && str[*i] != '\'')
		(*i)++;
	while (str[*i] && ft_issymbol(str[*i]))
		(*i)++;
	buf = ft_substr(str, l, (*i) - l);
	return (buf);
}
