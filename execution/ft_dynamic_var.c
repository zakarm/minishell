/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_dynamic_var.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zmrabet <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/02/23 17:40:25 by zmrabet           #+#    #+#             */
/*   Updated: 2023/02/23 21:36:34 by zmrabet          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

void	ft_shlvl_increment(t_list **env)
{
    char    *shlvl;

    shlvl = get_value_env(*env, "SHLVL");
    printf("|%s|\n", shlvl);
    if (!shlvl)
        ft_lstadd_back(env, ft_lstnew(ft_strdup("SHLVL"), ft_strdup("2")));
    else
    {
        while (*env)
        {
            if (!ft_strcmp("SHLVL", (*env)->key))
            {
                (*env)->value = ft_itoa(ft_atoi((*env)->value) + 1);
                break;
            }
            *env = (*env)->next;   
        }
    }
    
}