/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main_exec.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zmrabet <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/02/07 12:19:15 by zmrabet           #+#    #+#             */
/*   Updated: 2023/02/19 11:14:50 by zmrabet          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

void main_exec(char **exec_data)
{
    int err;
    err = execv("/bin/ls", &exec_data[0]);
    if (err == -1)
        printf("Error");
}

int main()
{
    char *exec_data[] = {"ls", "-la", NULL};
    main_exec(exec_data);
}
