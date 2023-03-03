/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_exec.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ael-mouz <ael-mouz@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/03/01 12:12:13 by ael-mouz          #+#    #+#             */
/*   Updated: 2023/03/03 19:09:47 by ael-mouz         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

char	*ft_get_cmd_path(t_list *env, char *cmd)
{
	char	**paths;
	char	*join;
	int		i;
	int		err;

	i = 0;
	err = 0;
	paths = NULL;
	paths = ft_split(get_value_env(env, "PATH"), ':');
	while (paths && paths[i] && !err)
	{
		join = NULL;
		join = ft_strjoin(ft_strdup(paths[i]), "/");
		join = ft_strjoin(join, cmd);
		if (!access(join, F_OK) && !access(join, X_OK))
			err = 1;
		else
			free(join);
		i++;
	}
	ft_matclear(paths);
	if (err)
		return (join);
	else
		return (NULL);
}

void	ft_exec_cmd_(t_cmd *cmd, t_list *env)
{
	char	*cmdl;
	char	**mat_env;

	if (!access(cmd->value[0], F_OK) && !access(cmd->value[0], X_OK))
	{
		mat_env = from_lst_to_matrix(env);
		execve(cmd->value[0], cmd->value, mat_env);
		ft_matclear(mat_env);
	}
	else
	{
		cmdl = ft_get_cmd_path(env, cmd->value[0]);
		if (!cmdl)
			printf("minishell : %s: command not found\n",
					cmd->value[0]);
		else
		{
			mat_env = from_lst_to_matrix(env);
			execve(cmdl, cmd->value, mat_env);
			ft_matclear(mat_env);
		}
		free(cmdl);
	}
}

void	command(t_cmd *cmd, t_list **env, t_list **exp)
{
	if (!ft_strcmp(cmd->value[0], "echo"))
		echo_exec(cmd->value);
	else if (!ft_strcmp(cmd->value[0], "exit"))
		exit_exec();
	else if (!ft_strcmp(cmd->value[0], "export"))
		export_exec(cmd->value, env, exp);
	else if (!ft_strcmp(cmd->value[0], "cd"))
		cd_exec(cmd->value, env);
	else if (!ft_strcmp(cmd->value[0], "pwd"))
		pwd_exec(env);
	else if (!ft_strcmp(cmd->value[0], "unset"))
		ft_unset_exec(cmd->value, env, exp);
	else if (!ft_strcmp(cmd->value[0], "env"))
		ft_env_exec(env);
	else if (!opendir(cmd->value[0]))
		ft_exec_cmd_(cmd, *env);
	else
		printf("minishell : %s:is a directory\n", cmd->value[0]);
}

void	ft_exec_cmd(t_cmd *cmd, t_list **env, t_list **exp)
{
	int		num_cmds;
	int		fds[ft_lstsize_cmd(cmd) - 1][2];
	pid_t	pid[ft_lstsize_cmd(cmd)];
	int		i;
	int		j;
	int		exit_status;
	t_files	fdl;

	num_cmds = ft_lstsize_cmd(cmd);
	i = 0;
	while (i < num_cmds - 1)
	{
		if (pipe(fds[i++]) == -1)
		{
			perror("minishell: pipe");
			exit(1);
		}
	}
	i = 0;
	while (cmd)
	{
		fdl.fd_in = -1;
		fdl.fd_out = -1;
		if (open_file_redirection(cmd->files, &fdl))
		{
			pid[i] = fork();
			if (pid[i] == -1)
			{
				perror("minishell: fork");
				exit(1);
			}
			else if (pid[i] == 0)
			{
				if (fdl.fd_in != -1)
					dup2(fdl.fd_in, 0);
				else if (i > 0)
					dup2(fds[i - 1][0], 0);
				if (fdl.fd_out != -1)
					dup2(fdl.fd_out, 1);
				else if (i < num_cmds - 1)
					dup2(fds[i][1], 1);
				j = 0;
				while (j < num_cmds - 1)
				{
					close(fds[j][0]);
					close(fds[j][1]);
					j++;
				}
				command(cmd, env, exp);
				exit(1);
			}
		}
		cmd = cmd->next;
		i++;
	}
	j = 0;
	while (j < num_cmds - 1)
	{
		close(fds[j][0]);
		close(fds[j][1]);
		j++;
	}
	i = 0;
	while (i < num_cmds)
		waitpid(pid[i++], &exit_status, 0);
}

// t_files	fdl;
// fdl.fd_in = 0;
// fdl.fd_out = 1;
// if (!open_file_and_dup(cmd->files, &fdl))
// 	return ;

// void	ft_exec_cmd(t_cmd *cmd, t_list **env, t_list **exp)
// {
// 	int	len;
// 	int	fd[2];
// 	int	fd_in;
// 	int	i;
// 	int pid[100000];

// 	i = 0;
// 	fd_in = dup(0);
// 	len = ft_lstsize_cmd(cmd) - 1;
// 	if (len == 0)
// 	{
// 		command(cmd, env, exp, fd);
// 		wait(NULL);
// 	}
// 	else
// 	{
// 		while (i++ < len)
// 		{
// 			// pipe(fd);
// 			// command(cmd, env, exp, fd);
// 			// close(fd[1]);
// 			// dup2(fd[0], 0);
// 			// close(fd[0]);
// 			// cmd = cmd->next;
// 		}
// 		// command(cmd, env, exp, fd);
// 		// wait(NULL);
// 		// close(fd[0]);
// 		// dup2(fd_in, 0);
// 		// close(fd_in);
// 	}
// }

// void	ft_exec_cmd(t_cmd *cmd, t_list **env, t_list **exp)
// {
// 	int		exit_status;
// 	pid_t	pid;
// 	int		pipefd[2];

// 	if (pipe(pipefd) < 0)
// 	{
// 		perror("minishel : pipe");
// 		exit(1);
// 	}
// 	while (cmd)
// 	{
// 		pid = fork();
// 		if (pid == 0)
// 		{
// 			if (cmd->prev)
// 			{
// 				dup2(pipefd[0], STDIN_FILENO);
// 				close(pipefd[1]);
// 			}
// 			if (cmd->next)
// 			{
// 				dup2(pipefd[1], STDOUT_FILENO);
// 				close(pipefd[0]);
// 			}
// 			command(cmd, env, exp);
// 			exit(1);
// 		}
// 		else if (pid < 0)
// 		{
// 			perror("minishell : fork");
// 			exit(1);
// 		}
// 		cmd = cmd->next;
// 	}
// 	close(pipefd[0]);
// 	close(pipefd[1]);
// 	while (wait(&exit_status) > 0)
// 		;
// }