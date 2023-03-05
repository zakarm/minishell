/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_tokenizer_utils.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ael-mouz <ael-mouz@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/02/07 12:27:58 by ael-mouz          #+#    #+#             */
/*   Updated: 2023/03/05 01:13:59 by ael-mouz         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

char	*ft_white_space(char *str, int *i)
{
	char	*buf;
	int		l;

	buf = NULL;
	l = *i;
	while (str[*i] == ' ')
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
	while (str[*i] && str[*i] != ' ' && str[*i] != '|' && str[*i] != '$'
		&& str[*i] != '>' && str[*i] != '<' && str[*i] != '\''
		&& str[*i] != '\"')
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
	if (str[*i] && str[*i] != ' ' && str[*i] != '$' && str[*i] != '\"'
		&& str[*i] != '\'')
		(*i)++;
	while (str[*i] && ft_issymbol(str[*i]))
		(*i)++;
	buf = ft_substr(str, l, (*i) - l);
	return (buf);
}
