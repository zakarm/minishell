/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zmrabet <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/02/07 11:01:31 by zmrabet           #+#    #+#             */
/*   Updated: 2023/02/07 11:47:23 by zmrabet          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void print_linked_list(t_list *head)
{
    while (head)
    {
        printf("%s=%s\n", head -> key, head -> value);
        head = head -> next;
    }
}

int    main(int argc, char **argv, char **env)
{
    char    *prompt;
    char    *cwd;
    char    *dir;
    t_list    *env_head;

    (void)argc;
    (void)argv;
    
    get_env(&env_head, env);
    while (1337)
    {
        cwd = getcwd(0, 0);
        if (!cwd)
            cwd = ft_strdup("Minishell");
        dir = ft_strdup("\033[0;37m╭─\033[0;33m ~");
        dir = ft_strjoin(dir, cwd);
        dir = ft_strjoin(dir, "\033[0;37m\n╰─❯ ");
        prompt = readline(dir);
        add_history(prompt);
        free(dir);
        free(prompt);
    }
}