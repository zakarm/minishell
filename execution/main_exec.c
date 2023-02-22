/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main_exec.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zmrabet <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/02/07 12:19:15 by zmrabet           #+#    #+#             */
/*   Updated: 2023/02/22 15:26:00 by zmrabet          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

static void	init_data(int *err, char ***splited, char **join, int *i)
{
	*err = -1;
	*splited = NULL;
	*join = NULL;
	*i = 0;
}

static char	*get_value_env(t_list *env, char *key)
{
	while (env)
	{
		if (!ft_strcmp(env->key, key))
			return (env->value);
		env = env->next;
	}
	return (NULL);
}

static char	**from_lst_to_matrix(t_list *env)
{
	char	**env_tab;
	char	*join;
	int		size;
	int		i;

	i = 0;
	size = ft_lstsize(env);
	env_tab = (char **)malloc(sizeof(char *) * size);
	if (!env_tab)
		return (NULL);
	while (env)
	{
		join = ft_strjoin(env->key, ft_strdup("="));
		env_tab[i] = ft_strjoin(join, env->value);
		i++;
		env = env->next;
	}
	env_tab[i] = NULL;
	return (env_tab);
}

void	main_exec(char **exec_data, t_list **env, t_list **exp)
{
	int		err;
	char	**splited;
	char	*join;
	int		i;
	int		pid;

	init_data(&err, &splited, &join, &i);
	if (!ft_strcmp(exec_data[0], "echo"))
		echo_exec("Hello", 1);
	else if (!ft_strcmp(exec_data[0], "exit"))
		exit_exec();
	else if (!ft_strcmp(exec_data[0], "export"))
		export_exec(exec_data, env, exp);
	else
	{
		splited = ft_split(get_value_env(*env, "PATH"), ':');
		while (err != 0 && splited[i])
		{
			join = ft_strjoin(splited[i], "/");
			err = access(ft_strjoin(ft_strdup(join), exec_data[0]), F_OK);
			if (err == 0)
			{
				pid = fork();
				if (pid == 0)
				{
					execve(ft_strjoin(join, exec_data[0]), &exec_data[0],
					from_lst_to_matrix(*env));
				}
				else if (pid > 0)
					wait(NULL);
				else
					exit(0);
			}
			i++;
		}
		if (!splited[i] && err != 0)
			printf("minishell: %s: command not found\n", exec_data[0]);
	}
}
