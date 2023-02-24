/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cd_exec.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ael-mouz <ael-mouz@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/02/24 14:59:50 by ael-mouz          #+#    #+#             */
/*   Updated: 2023/02/24 19:46:32 by ael-mouz         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"
#include <errno.h>

void	cd_HOME(t_list **env)
{
	t_list	*list;

	list = *env;
	while (list && ft_strcmp((list)->key, "HOME"))
	{
		list = (list)->next;
	}
	if (list)
	{
		if (chdir((list)->value) != 0)
		{
			write(2, "minishell: cd : ", 16);
			perror((list)->key);
		}
	}
	else
		write(2, "minishell: cd : HOME not set\n", 30);
}

void	set_pwd_oldpwd(t_list **env)
{
	t_list	*list;
	char	*old_pwd;
	char	*cwd;

	old_pwd = NULL;
	list = *env;
	while (list && ft_strcmp((list)->key, "PWD"))
	{
		list = (list)->next;
	}
	printf("pwd %s\n", (list)->key);
	if (list)
	{
		cwd = getcwd(0, 0);
		old_pwd = ft_strdup((list)->value);
		free((list)->value);
		(list)->value = ft_strdup(cwd);
		free(cwd);
	}
	list = *env;
	while (list && ft_strcmp((list)->key, "OLDPWD"))
	{
		list = (list)->next;
	}
	printf("oldpwd %s\n", (list)->key);
	if (list)
	{
		free((list)->value);
		(list)->value = ft_strdup(old_pwd);
		free(old_pwd);
	}
	list = *env;
}
void	cd_exec(char **p, t_list **env)
{
	// char	*pwd;
	if (!p[0])
		return ;
	else if (!p[1])
	{
		cd_HOME(env);
		printf("%s $HOME\n", p[0]);
	}
	else
	{
		if (chdir(p[1]) != 0)
		{
			write(2, "minishell: cd : ", 16);
			perror(p[1]);
		}
		set_pwd_oldpwd(env);
		print_linked_list(*env, "AFTER");
		// print
		// pwd = getcwd(0, 0);
		// printf("\n%s\n", pwd);
		// free(pwd);
	}
}
