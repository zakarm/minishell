/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_heredoc.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ael-mouz <ael-mouz@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/02/14 12:20:35 by zmrabet           #+#    #+#             */
/*   Updated: 2023/02/27 06:33:04 by ael-mouz         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

char	*ft_generate_file(int i)
{
	int		fd;
	char	*number;
	char	*file;

	fd = -1;
	number = NULL;
	number = ft_itoa(i);
	file = NULL;
	file = ft_strjoin(ft_strdup("/tmp/file"), number);
	if (access(file, F_OK) == 0)
		return (free(file), free(number), NULL);
	else
	{
		fd = open(file, O_RDWR | O_CREAT, 0644);
		if (fd < 0)
		{
			write(2, "minishell : open : error", 25);
			return (NULL);
		}
		close(fd);
	}
	free(number);
	return (file);
}

void	ft_open_heredoc(t_list *env, char *file, int fd, t_list *list)
{
	char	*prompt;
	char	*str;

	prompt = NULL;
	while (1)
	{
		prompt = readline("heredoc > ");
		if (!prompt || !ft_strcmp(prompt, list->value))
			break ;
		if (!access(file, F_OK) && !access(file, W_OK))
		{
			if (!ft_strcmp(list->key, "<DELIMITER>"))
			{
				str = ft_get_string(prompt, env);
				free(prompt);
				prompt = ft_strdup(str);
				free(str);
				ft_putendl_fd(prompt, fd);
				free(prompt);
			}
			else
				ft_putendl_fd(prompt, fd);
		}
		else
			break ;
	}
}

void	ft_heredoc(t_list **tokens, t_list *env)
{
	t_list	*list;
	char	*file;
	int		fd;
	int		i;

	list = *tokens;
	i = 0;
	file = NULL;
	while (list)
	{
		if (!ft_strcmp(list->key, "<DELIMITER>") || !ft_strcmp(list->key,
				"<DELIMITER-E>"))
		{
			file = ft_generate_file(i);
			while (!file)
				file = ft_generate_file(i++);
			printf("generate file : %s \n", file);
			fd = open(file, O_RDWR | O_CREAT, 0644);
			if (fd < 0)
			{
				write(2, "minishell : open : error", 25);
				return ;
			}
			ft_open_heredoc(env, file, fd, list);
			close(fd);
			free(file);
		}
		list = list->next;
	}
}
