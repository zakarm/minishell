/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expend.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ael-mouz <ael-mouz@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/02/09 19:33:31 by ael-mouz          #+#    #+#             */
/*   Updated: 2023/02/09 22:56:23 by ael-mouz         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

char	*ft_get_var(char *expend, int *i)
{
	int		l;
	char	*ch;

	ch = NULL;
	l = 0;
	if (expend[0] && expend[1] != '\0' && expend[ft_strlen(expend) - 1] == '\"')
	{
		while (expend[*i] && expend[*i] != '$')
			(*i)++;
		// printf("\nstart :%d \n", *i);
		(*i)++;
		l = *i;
		while (expend[*i] && expend[*i] != '\"' && expend[*i] != '\''
			&& expend[*i] != '@' && expend[*i] != '#' && expend[*i] != '%'
			&& expend[*i] != '^' && expend[*i] != '&' && expend[*i] != '*'
			&& expend[*i] != '(' && expend[*i] != '-' && expend[*i] != '+'
			&& expend[*i] != '=' && expend[*i] != '{' && expend[*i] != '}'
			&& expend[*i] != '[' && expend[*i] != ']' && expend[*i] != ':'
			&& expend[*i] != ';' && expend[*i] != '|' && expend[*i] != '?'
			&& expend[*i] != '/' && expend[*i] != '>' && expend[*i] != '<'
			&& expend[*i] != '.' && expend[*i] != ',' && expend[*i] != '~'
			&& expend[*i] != ' ' && expend[*i] != '$')
			(*i)++;
		// printf("\ni :%d len :%d \n", *i, *i - l);
		if (*i > l && *i > 0)
			ch = ft_substr(expend, l, *i - l);
		(*i)--;
		printf("\nvar :|%s|\n", ch);
	}
	return (ch);
}

char	*ft_get_value(t_list *env, char *expend, int *i, int *len)
{
	t_list	*list2;
	char	*var;

	var = NULL;
	list2 = env;
	var = ft_get_var(expend, i);
	if (var)
	{
		*len = ft_strlen(var);
		while (list2)
		{
			if (!ft_strcmp(var, list2->key))
			{
				var = list2->value;
				printf("\nvalue :|%s|\n", list2->value);
			}
			// printf("\nkey :|%s|\n", list2->key);
			list2 = list2->next;
		}
	}
	return (var);
}

void	ft_expend(t_list *tokens, t_list *env)
{
	char	*expend;
	char	*var;
	t_list	*list;
	int		i;
	int		len;
	char	*ch;
	int		k;

	ch = ft_strdup("");
	list = tokens;
	while (list)
	{
		if (!ft_strcmp(list->key, "<DOUBLE-Q>"))
		{
			i = 0;
			expend = list->value;
			len = 0;
			var = ft_get_value(env, expend, &i, &len);
			ch = ft_strjoin(ch, ft_substr(expend, 0, i - len));
			while (var)
			{
				k = i +1;
				ch = ft_strjoin(ch, var);
				len = 0;
				var = ft_get_value(env, expend, &i, &len);
				ch = ft_strjoin(ch, ft_substr(expend, k, i - len - k));
			}
            printf("\nchar :%s\n", ch);
			// ch = ft_strjoin(ch, ft_substr(expend, 0, i - len));
		}
		list = list->next;
	}
}
