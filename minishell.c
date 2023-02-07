/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ael-mouz <ael-mouz@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/02/06 09:44:39 by ael-mouz          #+#    #+#             */
/*   Updated: 2023/02/07 18:37:03 by ael-mouz         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	ft_split_prompt(char *str)
{
	char	*s;
	int		i;

	i = 0;
	if (str)
	{
		while (str[i])
		{
			s = NULL;
			if (!s)
				s = ft_special_char(str, &i);
			if (!s)
				s = ft_delimiter(str, &i);
			if (s)
			{
				printf("|--------------------------------------------------|\n");
				printf("|->|%s%s%s<-|\n", Red, s, White);
				printf("|--------------------------------------------------|\n");
			}
			free(s);
		}
	}
	free(str);
}

char	*ft_prompt(void)
{
	char	*prompt;
	char	*cwd;
	char	*dir;

	cwd = getcwd(0, 0);
	if (!cwd)
		cwd = ft_strdup("/minishell");
	dir = ft_strdup(Cyan);
	dir = ft_strjoin(dir, " ~");
	dir = ft_strjoin(dir, cwd);
	dir = ft_strjoin(dir, Green);
	dir = ft_strjoin(dir, " ❯ ");
	dir = ft_strjoin(dir, White);
	prompt = readline(dir);
	//prompt allocated
	add_history(prompt);
	free(dir);
	free(cwd);
	return (prompt);
}

int	main(void)
{
	char *prompt;

	prompt = NULL;
	signal(SIGINT, sigint_handler);
	while (1337)
	{
		prompt = ft_prompt();
		if (!prompt)
			return (0);
		ft_split_prompt(prompt);
		// system("leaks minishell");
	}
}