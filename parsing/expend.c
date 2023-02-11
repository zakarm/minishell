/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expend.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ael-mouz <ael-mouz@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/02/09 19:33:31 by ael-mouz          #+#    #+#             */
/*   Updated: 2023/02/11 17:13:39 by ael-mouz         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"


void	ft_expend_var(t_list *tokens, t_list *env)
{
	char	*expend;
	t_list	*list;
	char	*ch;
	int		i;
	int		k;

	ch = NULL;
	list = tokens;
	while (tokens)
	{
		if (!ft_strcmp(tokens->key, "<VARIABLE>"))
		{
			expend = tokens->value;
			tokens->value = ft_strdup(ch);	
			printf("value -> %s\n", ch);
			free(ch);
		}
		tokens =tokens->next;
	}
	tokens = list;
}
