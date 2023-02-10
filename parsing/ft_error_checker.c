/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_error_checker.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zmrabet <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/02/10 09:00:53 by zmrabet           #+#    #+#             */
/*   Updated: 2023/02/10 09:50:24 by zmrabet          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

static void redirection_checker(char *prev, char *next)
{
    if (prev)
    {
        if (ft_strcmp(prev,"<APPEND>") || ft_strcmp(prev,"<HERDOC>")||
        ft_strcmp(prev,"<PIPE>") || ft_strcmp(prev,"<PIPE>"))
            printf("Syntax Error");
    }
    if (next)
    {
        if (ft_strcmp(next,"<APPEND>") || ft_strcmp(next,"<HERDOC>"))
            printf("Syntax Error");
    }
    else
        perror("syntax error near unexpected token `newline`");
}

void ft_error_checker(t_list **tokens)
{
    t_list *lst;

    lst = *tokens;
    while (lst)
    {
        if (ft_strcmp(lst->key, "<IN-REDIR>"))
            redirection_checker(lst->prev, lst->next);
        lst = lst->next;
    }
}