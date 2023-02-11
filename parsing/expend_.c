/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expend_.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ael-mouz <ael-mouz@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/02/10 21:37:31 by ael-mouz          #+#    #+#             */
/*   Updated: 2023/02/11 16:14:36 by ael-mouz         ###   ########.fr       */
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

char	*ft_get_var(char *str, int *i, int *s, int *len)
{
	char	*var;

	var = NULL;
	if (str[*i])
	{
		while (str[*i] && str[*i] != '$')
			(*i)++;
		(*i)++;
		*s = *i;
		while (str[*i] && ft_issymbol(str[*i]))
			(*i)++;
		var = ft_substr(str, *s - 1, *i - *s + 1);
		*len = *i - *s + 1;
	}
	printf("var: |%s| \n", var);
	return (var);
}

char	*ft_get_value(t_list *env, char *var)
{
	t_list	*head;
	char	*value;

	head = env;
	value = NULL;
	while (env)
	{
		if (!ft_strcmp(&var[1], env->key))
			value = ft_strdup(env->value);
		env = env->next;
	}
	if (!value)
		value = ft_strdup("");
	env = head;
	free(var);
	return (value);
}

void	ft_expend(t_list *tokens, t_list *env)
{
	t_list *head;
	head = tokens;
	char *var = NULL;
	char *value = NULL;
	char *str = NULL;
	char *ptr = NULL;
	(void)env;
	while (tokens)
	{
		if (!ft_strcmp(tokens->key, "<DOUBLE-Q>"))
		{
			int i = 0;
			int s = 0;
			int len = 0;
			if (ft_strcmp(tokens->value, "\"") && ft_strcmp(tokens->value,
					"\"\""))
			{
				char *Q = tokens->value;
				str = NULL;
				if (!str)
					str = ft_strdup("");
				var = ft_get_var(Q, &i, &s, &len);
				ptr = ft_substr(Q, 0, s - 1);
				str = ft_strjoin(str, ptr);
				free(ptr);
				while (var)
				{
					int k = i;
					value = ft_get_value(env, var);
					str = ft_strjoin(str, value);
					free(value);
					var = ft_get_var(Q, &i, &s, &len);
					ptr = ft_substr(Q, k, i - k - len);
					str = ft_strjoin(str, ptr);
					free(ptr);
				}
				tokens->value = str;
				free(Q);
			}
		}
		tokens = tokens->next;
	}
	tokens = head;
}