/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_tokenizer.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ael-mouz <ael-mouz@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/02/08 11:24:04 by zmrabet           #+#    #+#             */
/*   Updated: 2023/02/24 13:43:14 by ael-mouz         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

char	*ft_special_char(char *str, int *i)
{
	char	*buf;

	buf = NULL;
	if (str[*i] && str[*i + 1] && str[*i] == '<' && str[*i + 1] == '<')
		buf = ft_strdup("<<");
	else if (str[*i] && str[*i + 1] && str[*i] == '>' && str[*i + 1] == '>')
		buf = ft_strdup(">>");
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
	char	*buf;

	buf = NULL;
	if (str[*i] == '\"')
		buf = ft_word(str, i, str[*i]);
	else if (str[*i] == '\'')
		buf = ft_word(str, i, str[*i]);
	else if (str[*i] == ' ')
		buf = ft_white_space(str, i);
	else if (str[*i] == '$')
		buf = ft_variable(str, i);
	else if (str[*i] == '-')
		buf = ft_word_(str, i);
	else
		buf = ft_word_(str, i);
	return (buf);
}

int	ft_isspace(char *s)
{
	int	i;

	i = 0;
	while (s[i] && s[i] == ' ')
		i++;
	if ((int)ft_strlen(s) == i)
		return (1);
	return (0);
}

int	ft_tokenizer(t_list **tokens, char *str)
{
	char	*s;
	int		i;

	i = 0;
	if (str)
	{
		while (str[i])
		{
			s = NULL;
			if (!s)
				s = ft_special_char(str, &i);
			if (!s)
				s = ft_delimiter(str, &i);
			if (s)
			{
				if (ft_isspace(s) && !str[i])
					return (free(s), 0);
				ft_lexer(tokens, s);
			}
			free(s);
		}
	}
	return (0);
}
