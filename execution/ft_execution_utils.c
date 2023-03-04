/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_execution_utils.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zmrabet <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/02/26 13:00:09 by zmrabet           #+#    #+#             */
/*   Updated: 2023/03/04 14:39:23 by zmrabet          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

char	*get_value_env(t_list *env, char *key)
{
	while (env)
	{
		if (!ft_strcmp(env->key, key))
			return (env->value);
		env = env->next;
	}
	return (NULL);
}

t_list	*get_lst_env(t_list *env, char *key)
{
	while (env)
	{
		if (!ft_strcmp(env->key, key))
			return (env);
		env = env->next;
	}
	return (NULL);
}

char	**from_lst_to_matrix(t_list *env)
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

void	ft_free_fds(int **fds, t_cmd *cmd)
{
	int	i;

	i = 0;
	while (i < ft_lstsize_cmd(cmd) - 1)
	{
		free(fds[i]);
		i++;
	}
	free(fds);
}

/*----------------------------------------*/
// static void	init_data(int *err, char **data, char **join, int *i)
// {
// 	*err = -1;
// 	*data = NULL;
// 	*join = NULL;
// 	*i = 0;
// }
/*----------------------------------------*/
// void	ft_fork_process(char *join, t_list **env, char **exec_data, int err)
// {
// 	int		pid;
// 	char	**mat_env;

// 	if (err == 0)
// 	{
// 		pid = fork();
// 		if (pid == 0)
// 		{
// 			if (!join)
// 				join = ft_strdup("");
// 			mat_env = from_lst_to_matrix(*env);
// 			join = ft_strjoin(join, exec_data[0]);
// 			execve(join, &exec_data[0], mat_env);
// 			ft_matclear(mat_env);
// 		}
// 		else if (pid > 0)
// 			wait(NULL);
// 		else
// 			exit(0);
// 		free(join);
// 		join = NULL;
// 	}
// }
/*----------------------------------------*/
// void	ft_execution(char **exec_data, t_list **env, char **splited)
// {
// 	int		err;
// 	char	*join;
// 	char	*data;
// 	int		i;

// 	init_data(&err, &data, &join, &i);
// 	if (splited && exec_data[0][0] != '.' && !ft_strchr(exec_data[0], '/'))
// 	{
// 		while (err != 0 && splited[i])
// 		{
// 			join = ft_strjoin(ft_strdup(splited[i]), "/");
// 			data = ft_strjoin(ft_strdup(join), exec_data[0]);
// 			err = access(data, F_OK);
// 			free(data);
// 			if (err != 0)
// 				free(join);
// 			else
// 				break ;
// 			i++;
// 		}
// 	}
// 	else
// 	{
// 		if (!opendir(exec_data[0]))
// 			err = access(exec_data[0], F_OK);
// 		else
// 		{
// 			printf("minishell: %s: Is a directory\n", exec_data[0]);
// 			ft_matclear(splited);
// 			return ;
// 		}
// 	}
// 	ft_fork_process(join, env, exec_data, err);
// 	if (!splited && err != 0)
// 	{
// 		printf("minishell: %s: No such file or directory\n", exec_data[0]);
// 		return ;
// 	}
// 	else if ((!splited && !splited[0]) || err != 0)
// 		printf("minishell: %s: command not found\n", exec_data[0]);
// 	if (splited)
// 		ft_matclear(splited);
// }
/*----------------------------------------*/
// void	main_exec(char **exec_data, t_list **files, t_list **env, t_list **exp)
// {
// 	char	**splited;
// 	t_files	fd;

// 	fd.fd_in = -1;
// 	fd.fd_out = -1;
// 	splited = NULL;
// 	if (open_file_redirection(*files, &fd))
// 	{
// 		if (!ft_strcmp(exec_data[0], "echo"))
// 			echo_exec(exec_data);
// 		else if (!ft_strcmp(exec_data[0], "exit"))
// 			exit_exec();
// 		else if (!ft_strcmp(exec_data[0], "export"))
// 			export_exec(exec_data, env, exp);
// 		else if (!ft_strcmp(exec_data[0], "cd"))
// 			cd_exec(exec_data, env);
// 		else if (!ft_strcmp(exec_data[0], "pwd"))
// 			pwd_exec(env);
// 		else if (!ft_strcmp(exec_data[0], "unset"))
// 			ft_unset_exec(exec_data, env, exp);
// 		else if (!ft_strcmp(exec_data[0], "env"))
// 			ft_env_exec(env);
// 		else
// 		{
// 			splited = ft_split(get_value_env(*env, "PATH"), ':');
// 			ft_execution(exec_data, env, splited);
// 		}
// 	}
// }