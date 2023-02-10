/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expend.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ael-mouz <ael-mouz@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/02/09 19:33:31 by ael-mouz          #+#    #+#             */
/*   Updated: 2023/02/10 21:39:18 by ael-mouz         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int	ft_issymbol(char c)
{
	if (c != '\"' && c != '\'' && c != '@' && c != '#' && c != '%' && c != '^'
		&& c != '&' && c != '*' && c != '(' && c != '-' && c != '+' && c != '='
		&& c != '{' && c != '}' && c != '[' && c != ']' && c != ':' && c != ';'
		&& c != '|' && c != '?' && c != '/' && c != '>' && c != '<' && c != '.'
		&& c != ',' && c != '~' && c != ' ' && c != '$')
		return (1);
	else
		return (0);
}

char	*ft_get_var(char *expend, int *i)
{
	int		l;
	char	*ch;
	char	*str;

	str = NULL;
	ch = NULL;
	l = 0;
	if (expend[0] && expend[1] != '\0' && expend[ft_strlen(expend) - 1] == '\"')
	{
		while (expend[*i] && expend[*i] != '$')
			(*i)++;
		if (expend[*i] == '$')
			ch = ft_strdup("$");
		(*i)++;
		l = *i;
		while (expend[*i] && ft_issymbol(expend[*i]))
			(*i)++;
		str = ft_substr(expend, l, *i - l);
		ch = ft_strjoin(ch, str);
		printf("\nvar :|%s|\n", ch);
	}
	free(str);
	return (ch);
}

char	*ft_get_value(t_list *env, char *expend, int *i, int *len)
{
	t_list	*list2;
	char	*var;
	int m = 0;

	var = NULL;
	list2 = env;
	var = ft_get_var(expend, i);
	if (var)
	{
		*len = ft_strlen(var);
		while (list2)
		{
			if (!ft_strcmp(&var[1], list2->key))
			{
				free(var);
				var = list2->value;
				m= 1;
				printf("\nvalue : |%s|\n", list2->value);
				break ;
			}
			list2 = list2->next;
		}
	}
	// if(m== 0)
	// 	var  = ft_strdup("");
	return (var);
}

char	*ft_get_char(t_list *env, int i, int k, char *expend)
{
	int		len;
	char	*ch;
	char	*var;
	char	*str;

	str = NULL;
	var = NULL;
	ch = ft_strdup("");
	len = 0;
	var = ft_get_value(env, expend, &i, &len);
	str = ft_substr(expend, 0, i - len);
	ch = ft_strjoin(ch, str);
	free(str);
	while (var)
	{
		k = i;
		ch = ft_strjoin(ch, var);
		len = 0;
		// free(var);
		var = ft_get_value(env, expend, &i, &len);
		str = ft_substr(expend, k, i - len - k);
		ch = ft_strjoin(ch, str);
		free(str);
	}
	return (ch);
}

void	ft_expend(t_list *tokens, t_list *env)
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
		if (!ft_strcmp(tokens->key, "<DOUBLE-Q>"))
		{
			expend = tokens->value;
			i = 0;
			k = 0;
			if (ft_strcmp(expend, ""))
				ch = ft_get_char(env, i, k, expend);
			tokens->value = ft_strdup(ch);	
			printf("value -> %s\n", ch);
			free(ch);
		}
		tokens =tokens->next;
	}
	tokens = list;
}
