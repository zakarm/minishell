/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main_exec.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zmrabet <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/02/07 12:19:15 by zmrabet           #+#    #+#             */
/*   Updated: 2023/02/19 15:12:35 by zmrabet          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

static char *get_value_env(t_list *env, char *key)
{
    while (env)
    {
        if (!ft_strcmp(env->key, key))
            return (env->value);
        env = env -> next;
    }
    return (NULL);
}

void main_exec(char **exec_data, t_list *env)
{
    int err;
    char **splited;
    char *join;
    int i;

    err = -1;
    splited = NULL;
    join = NULL;
    i = 0;
    if (!ft_strcmp(exec_data[0], "echo"))
        echo_exec("Hello", 1);
    else if (!ft_strcmp(exec_data[0], "exit"))
        exit_exec();
    else
    {
        splited = ft_split(get_value_env(env, "PATH"), ':');
        while (err != 0 && splited[i])
        {
            join = ft_strjoin(splited[i], "/");
            err = access(ft_strjoin(ft_strdup(join), exec_data[0]), F_OK);
            if (err == 0)
                execv(ft_strjoin(join, exec_data[0]), &exec_data[0]);
            i++;
        }
        if (!splited[i] && err != 0)
            printf("minishell: %s: command not found\n", exec_data[0]);
            
    }
   
}