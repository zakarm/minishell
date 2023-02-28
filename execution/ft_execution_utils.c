/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_execution_utils.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zmrabet <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/02/26 13:00:09 by zmrabet           #+#    #+#             */
/*   Updated: 2023/02/28 16:20:18 by zmrabet          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

static void	init_data(int *err, char **data, char **join, int *i)
{
	*err = -1;
	*data = NULL;
	*join = NULL;
	*i = 0;
}

static char	**from_lst_to_matrix(t_list *env)
{
	char	**env_tab;
	char	*join;
	int		size;
	int		i;

	i = 0;
	size = ft_lstsize(env);
	env_tab = (char **)malloc(sizeof(char *) * (size + 1));
	if (!env_tab)
		return (NULL);
	while (env)
	{
		join = ft_strjoin(ft_strdup(env->key), "=");
		env_tab[i] = ft_strjoin(join, env->value);
		i++;
		env = env->next;
	}
	env_tab[i] = NULL;
	return (env_tab);
}

void	ft_fork_process(char *join, t_list **env, char **exec_data, int err)
{
	int		pid;
	char	**mat_env;

	if (err == 0)
	{
		pid = fork();
		if (pid == 0)
		{
			if (!join)
				join = ft_strdup("");
			mat_env = from_lst_to_matrix(*env);
			join = ft_strjoin(join, exec_data[0]);
			execve(join, &exec_data[0], mat_env);
			ft_matclear(mat_env);
		}
		else if (pid > 0)
			wait(NULL);
		else
			exit(0);
		free(join);
		join = NULL;
	}
}

void	ft_execution(char **exec_data, t_list **env, char **splited,
				t_files *fd)
{
	int		err;
	char	*join;
	char	*data;
	int		i;

	(void)fd;
	init_data(&err, &data, &join, &i);
	if (splited && exec_data[0][0] != '.' && !ft_strchr(exec_data[0], '/'))
	{
		while (err != 0 && splited[i])
		{
			join = ft_strjoin(ft_strdup(splited[i]), "/");
			data = ft_strjoin(ft_strdup(join), exec_data[0]);
			err = access(data, F_OK);
			free(data);
			if (err != 0)
				free(join);
			else
				break ;
			i++;
		}
	}
	else
		err = access(exec_data[0], F_OK);
	ft_fork_process(join, env, exec_data, err);
	close(fd->fd_in);
	close(fd->fd_out);
	dup2(fd->o_fd_in, 0);
	dup2(fd->o_fd_out, 1);
	close(fd->o_fd_in);
	close(fd->o_fd_out);
	if (!splited && err != 0)
	{
		printf("minishell: %s: No such file or directory\n", exec_data[0]);
		return ;
	}
	else if ((!splited && !splited[0]) || err != 0)
		printf("minishell: %s: command not found\n", exec_data[0]);
	if (splited)
		ft_matclear(splited);
}
