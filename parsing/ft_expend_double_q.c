/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_expend_double_q.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zmrabet <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/02/10 21:37:31 by ael-mouz          #+#    #+#             */
/*   Updated: 2023/03/09 22:35:05 by zmrabet          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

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

static char	*get_var_name(char *temp, int *counter)
{
	int		start;
	int		len;
	char	*var;

	len = 0;
	var = NULL;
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
	return (var);
}

static char	*ft_get_string_value(char *temp, int *counter, t_list *env)
{
	char	*var;
	char	*value;
	char	*exit;

	var = NULL;
	value = NULL;
	var = get_var_name(temp, counter);
	if (var)
	{
		if ((var[0] < '0' || var[0] > '9') && get_value_env(env, var))
			value = ft_strdup(get_value_env(env, var));
		else if (var[0] >= '0' && var[0] <= '9')
			value = ft_substr(var, 1, ft_strlen(var) - 1);
	}
	else if (temp[*counter] == '?')
	{
		exit = ft_itoa(g_exit_status);
		(*counter)++;
		value = exit;
	}
	else if (temp[*counter - 1] == '$')
		value = ft_strdup("$");
	return (free(var), value);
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
