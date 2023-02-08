/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_tokenizer.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zmrabet <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/02/08 11:24:04 by zmrabet           #+#    #+#             */
/*   Updated: 2023/02/08 14:37:49 by zmrabet          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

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
			if (s)
                ft_lexer(tokens, s);
			free(s);
		}
	}
	free(str);
}
