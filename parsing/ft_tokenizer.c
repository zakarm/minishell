/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_tokenizer.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zmrabet <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/02/08 11:24:04 by zmrabet           #+#    #+#             */
/*   Updated: 2023/02/08 13:48:56 by zmrabet          ###   ########.fr       */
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
			{
				// printf("|--------------------------------------------------|\n");
				// printf("|->|%s%s%s<-|\n", Red, s, White);
				// printf("|--------------------------------------------------|\n");
                ft_lexer(tokens, s);
			}
			free(s);
		}
	}
	free(str);
}
