/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_tokenizer.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zmrabet <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/02/08 11:24:04 by zmrabet           #+#    #+#             */
/*   Updated: 2023/02/10 15:40:54 by zmrabet          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

static int	ft_isspace(char *s)
{
	int i;
	i = 0;
	
	while (s[i] == ' ')
		i++;
	if ((int)ft_strlen(s) == i)
		return (1);
	return (0);
}

void	ft_tokenizer(t_list **tokens, char *str)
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
			if (ft_isspace(s) && !str[i + 1])
				return ;
			if (s)
                ft_lexer(tokens, s);
			free(s);
		}
	}
	free(str);
}
