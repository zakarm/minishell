/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   echo_exec.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ael-mouz <ael-mouz@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/02/07 11:21:43 by zmrabet           #+#    #+#             */
/*   Updated: 2023/02/24 13:43:14 by ael-mouz         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

void	echo_exec(char *s, int bool)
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

#include <stdio.h>
#include <string.h>

int    isflagnl(char *s)
{
    int i;

    i = 0;
    while (s[i] && s[i] == 'n')
        i++;
    if ((int)strlen(s) == i)
        return (1);
    return (0);
}

void    echo(char **data)
{
    int i;
    int nl;

    i = 2;
    nl = 0;
    if (data[1] && data[1][0] == '-')
    {
        if (isflagnl(&data[1][1]))
            nl = 1;
        else
            printf("%s", data[1]);
    }
    else
        printf("%s", data[1]);
    
    while (data[i])
    {
        printf("%s", data[i]);
        i++;
    }
    if (!nl)
        printf("\n");
}

int main(void)
{
    char *data[] = {"echo", "-n", "-nnn", "dara", "-nnnnnnnnnn", NULL};
    echo(data);
}


//bool == 1 with \n else not
