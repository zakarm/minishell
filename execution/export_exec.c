/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   export_exec.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zmrabet <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/02/13 13:06:34 by zmrabet           #+#    #+#             */
/*   Updated: 2023/02/20 15:12:40 by zmrabet          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int    len_matrix(char **matrix)
{
    int i;

    i = 0;
    if (!matrix)
        return (i);
    while (matrix[i])
        i++;
    return (i);
}

void    export_printer(t_list **exp)
{
    t_list *lst;

    lst = *exp;
    while (lst)
    {
        if (lst->value)
            printf("declare -x %s = %s\n", lst->key, lst->value);
        lst = lst->next;
    }
}

void    export_exec(char **data, t_list **env, t_list **exp)
{
    int     i;
    int     len_tab;
    char    **tab;

    i = 1;
    tab = NULL;
    if (len_matrix(data) == 1 && !ft_strcmp(data[0], "export"))
        export_printer(exp);
    while (data[i])
    {
        //printf("%s", data[i]);
        tab = ft_split(data[i], '=');
        if (!tab)
            return ;
        len_tab = len_matrix(tab);
        if (len_matrix(tab) == 2)
            ft_lstadd_back(env, ft_lstnew(ft_strdup(tab[0]), ft_strdup(tab[1])));
        ft_lstadd_back(exp, ft_lstnew(ft_strdup(tab[0]),ft_strdup(tab[1])));
        ft_matclear(tab);
        i++;
    }
}