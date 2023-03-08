/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_heredoc.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zmrabet <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/02/14 12:20:35 by zmrabet           #+#    #+#             */
/*   Updated: 2023/03/08 18:54:22 by zmrabet          ###   ########.fr       */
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
			return (write(2, "minishell : open : error", 25), NULL);
		close(fd);
	}
	free(number);
	return (file);
}

static void	heredoc_handler(int signum)
{
	if (signum == SIGINT)
	{
		g_exit_status = -1;
		ioctl(STDIN_FILENO, TIOCSTI, "\n");
		rl_replace_line("", 0);
		rl_on_new_line();
		//rl_redisplay();
	}
}
// if (g_heredoc_status)
// 		{
// 			g_heredoc_status = 0;
// 			break ;
// 		}

static int	ft_open_heredoc(t_list *env, char *file, int fd, t_list *list)
{
	char	*prompt;
	char	*value;

	signal(SIGINT, &heredoc_handler);
	while (1)
	{
		if (g_exit_status == -1)
		{
			g_exit_status = 1;
			printf("\n");
			signal(SIGINT, &sigint_handler);
			return (-1);
		}
		prompt = NULL;
		prompt = readline("heredoc > ");
		if (!prompt || access(file, F_OK) || access(file, W_OK)
			|| !ft_strcmp(prompt, list->value))
		{
			free(prompt);
			g_exit_status = 0;
			return (0);
		}
		else
		{
			value = ft_get_string(prompt, env);
			if (!ft_strcmp(list->key, "<DELIMITER>"))
				ft_putendl_fd(value, fd);
			else
				ft_putendl_fd(prompt, fd);
			free(prompt);
			free(value);
		}
	}
}

char	*ft_open_generate_file(t_list *env, t_list *list)
{
	char	*file;
	int		fd;
	int		i;

	i = 0;
	file = NULL;
	file = ft_generate_file(i);
	while (!file)
		file = ft_generate_file(i++);
	fd = open(file, O_RDWR | O_CREAT, 0644);
	if (fd < 0)
		return (write(2, "minishell : open : error", 25), NULL);
	if (ft_open_heredoc(env, file, fd, list) == -1)
		return (close(fd), NULL);
	close(fd);
	return (file);
}

int 	ft_heredoc(t_list **tokens, t_list *env)
{
	t_list	*list;
	char	*file;

	file = NULL;
	list = *tokens;
	while (list)
	{
		if (!ft_strcmp(list->key, "<DELIMITER>") || !ft_strcmp(list->key,
				"<DELIMITER-E>"))
		{
			file = ft_open_generate_file(env, list);
			if (file)
			{
				free(list->key);
				list->key = ft_strdup("<FILE-IN>");
				free(list->value);
				list->value = ft_strdup(file);
				free(file);
			}
			else
				return (0);
		}
		list = list->next;
	}
	return (1);
}
