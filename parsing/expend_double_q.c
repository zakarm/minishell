/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expend_double_q.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zmrabet <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/02/10 21:37:31 by ael-mouz          #+#    #+#             */
/*   Updated: 2023/02/26 15:34:58 by zmrabet          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

int	ft_issymbol(char c)
{
	if (c != '\"' && c != '\'' && c != '@' && c != '#' && c != '%' && c != '^'
		&& c != '&' && c != '*' && c != '(' && c != '-' && c != '+' && c != '='
		&& c != '{' && c != '}' && c != '[' && c != ']' && c != ':' && c != ';'
		&& c != '|' && c != '?' && c != '/' && c != '>' && c != '<' && c != '.'
		&& c != ',' && c != '~' && c != ' ' && c != '$' && c != '!' && c != '`')
		return (1);
	else
		return (0);
}

char	*ft_get_var(char *str, int *i, int *s, int *len)
{
	char	*var;

	var = NULL;
	if (str[*i])
	{
		while (str[*i] && str[*i] != '$')
			(*i)++;
		if (str[*i] && str[*i] == '$')
			(*i)++;
		*s = *i;
		while (str[*i] && ft_issymbol(str[*i]))
			(*i)++;
		var = ft_substr(str, *s - 1, *i - *s + 1);
		*len = *i - *s + 1;
	}
	return (var);
}

char	*ft_get_value(t_list *env, char *var)
{
	t_list	*head;
	char	*value;
	char	*trim;

	trim = NULL;
	head = env;
	value = NULL;
	while (env)
	{
		trim = ft_strtrim(var, "$");
		if (!ft_strcmp(trim, env->key))
			value = ft_strdup(env->value);
		env = env->next;
		free(trim);
	}
	if (!value)
		value = ft_strdup("");
	env = head;
	free(var);
	return (value);
}

char	*ft_get_string(t_list *env, int *i, char *Q)
{
	t_expend	expend;

	expend.len = 0;
	expend.s = 0;
	expend.var = NULL;
	expend.value = NULL;
	expend.ptr = NULL;
	expend.e_res = NULL;
	expend.e_res = ft_strdup("");
	expend.var = ft_get_var(Q, i, &expend.s, &expend.len);
	expend.ptr = ft_substr(Q, 0, expend.s - 1);
	expend.e_res = ft_strjoin(expend.e_res, expend.ptr);
	free(expend.ptr);
	while (expend.var)
	{
		expend.k = *i;
		expend.value = ft_get_value(env, expend.var);
		expend.e_res = ft_strjoin(expend.e_res, expend.value);
		free(expend.value);
		expend.var = ft_get_var(Q, i, &expend.s, &expend.len);
		expend.ptr = ft_substr(Q, expend.k, *i - expend.k - expend.len);
		expend.e_res = ft_strjoin(expend.e_res, expend.ptr);
		free(expend.ptr);
	}
	return (expend.e_res);
}

void	ft_expend(t_list *tokens, t_list *env)
{
	t_list	*head;
	char	*str;
	char	*temp;
	int		i;

	str = NULL;
	head = tokens;
	while (tokens)
	{
		if (!ft_strcmp(tokens->key, "<DOUBLE-Q>"))
		{
			if (ft_strcmp(tokens->value, "\"") && ft_strcmp(tokens->value,
					"\"\""))
			{
				i = 0;
				temp = tokens->value;
				str = ft_get_string(env, &i, temp);
				free(temp);
				tokens->value = str;
			}
		}
		tokens = tokens->next;
	}
	tokens = head;
}
