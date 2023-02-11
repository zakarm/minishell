/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_tokenizer.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ael-mouz <ael-mouz@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/02/08 11:24:04 by zmrabet           #+#    #+#             */
/*   Updated: 2023/02/11 23:28:13 by ael-mouz         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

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
	(void)tokens;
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
