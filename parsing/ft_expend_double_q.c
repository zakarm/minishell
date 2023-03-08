/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_expend_double_q.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ael-mouz <ael-mouz@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/02/10 21:37:31 by ael-mouz          #+#    #+#             */
/*   Updated: 2023/03/08 22:52:09 by ael-mouz         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

int	ft_issymbol(char c)
{
	if (c != '\"' && c != '\'' && c != '@' && c != '#' && c != '%' && c != '^'
		&& c != '&' && c != '*' && c != '(' && c != '-' && c != '+' && c != '='
		&& c != '{' && c != '}' && c != '[' && c != ']' && c != ':' && c != ';'
		&& c != '|' && c != '?' && c != '/' && c != '>' && c != '<' && c != '.'
		&& c != ',' && c != '~' && c != '$' && c != '!' && c != '`' && c != ' '
		&& c != '\f' && c != '\t' && c != '\n' && c != '\r' && c != '\v')
		return (1);
	else
		return (0);
}

static char	*ft_get_string_(char *temp, int *counter)
{
	int		start;
	int		len;
	char	*str;

	start = *counter;
	len = 0;
	str = NULL;
	while (temp[*counter] && temp[*counter] != '$')
	{
		len++;
		(*counter)++;
	}
	if (len)
		str = ft_substr(temp, start, len);
	return (str);
}
#include <string.h>
static char	*ft_get_string_value(char *temp, int *counter, t_list *env)
{
	int		start;
	int		len;
	char	*var;
	char	*value;
	char	*exit;

	len = 0;
	var = NULL;
	value = NULL;
	if (temp[*counter])
		(*counter)++;
	start = *counter;
	while (temp[*counter] && ft_issymbol(temp[*counter]))
	{
		len++;
		(*counter)++;
	}
	if (len)
		var = ft_substr(temp, start, len);
	if (var)
	{
		exit = ft_substr(var, 1, ft_strlen(var) - 1);
		if (var[0] < '0' || var[0] > '9')
			value = ft_strdup(get_value_env(env, var));
		else
			value = exit;
	}
	else if (temp[*counter] == '?')
	{
		exit = ft_itoa(g_exit_status);
		value = exit;
		(*counter)++;
	}
	else if (temp[start - 1] == '$')
		value = ft_strdup("$");
	free(var);
	return (value);
}

char	*ft_get_string(char *temp, t_list *env)
{
	int		counter;
	char	*resault;
	char	*str;
	char	*value;

	counter = 0;
	resault = ft_strdup("");
	while (temp[counter])
	{
		value = NULL;
		str = ft_get_string_(temp, &counter);
		if (str)
			resault = ft_strjoin(resault, str);
		free(str);
		value = ft_get_string_value(temp, &counter, env);
		if (value)
			resault = ft_strjoin(resault, value);
		free(value);
	}
	return (resault);
}

void	ft_expend(t_list **tokens, t_list *env)
{
	t_list	*list;
	char	*resault;

	list = *tokens;
	while (list)
	{
		if (!ft_strcmp(list->key, "<DOUBLE-Q>"))
		{
			resault = ft_get_string(list->value, env);
			free(list->value);
			list->value = ft_strdup(resault);
			free(resault);
		}
		list = list->next;
	}
}
