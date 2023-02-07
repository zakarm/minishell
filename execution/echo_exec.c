/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   echo_exec.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zmrabet <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/02/07 11:21:43 by zmrabet           #+#    #+#             */
/*   Updated: 2023/02/07 11:21:44 by zmrabet          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

//bool == 1 with \n else not
void echo_exec(char *s, int bool)
{
    if (s)
    {
        if (!bool)
            printf("%s", s);
        else
            printf("%s\n", s);
    }
    else if (!bool)
        return ;
    else
        printf("\n");
}