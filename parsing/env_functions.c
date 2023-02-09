/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   env_functions.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zmrabet <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/02/07 10:57:53 by zmrabet           #+#    #+#             */
/*   Updated: 2023/02/09 10:43:30 by zmrabet          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

void get_env(t_list **head, char **env)
{
    int i;
    char **splited;

    i = 0;
    while (env[i])
    {
        splited = ft_split(env[i], '=');
        ft_lstadd_back(head, ft_lstnew(splited[0], splited[1]));
        i++; 
    }
}

char *get_value_by_key(t_list *env, char *str)
{
    int i;

    i = 0;
    while (env)
    {
        if (!ft_strcmp(env->key, str))
            return (env->value);
        env = env->next;
    }
    return (0);
}

void set_value(t_list **env, t_list *new)
{
    ft_lstadd_back(env, new);
}