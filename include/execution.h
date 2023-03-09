/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execution.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zmrabet <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/02/28 14:18:47 by zmrabet           #+#    #+#             */
/*   Updated: 2023/03/08 23:26:20 by zmrabet          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef EXECUTION_H
# define EXECUTION_H

# include "parsing.h"

//--------------------------EXEC--------------------------
typedef struct s_info
{
	pid_t	*pid;
	int		**fds;
	int		num_cmds;
	int		i;
}			t_info;

/*----------------ft_cd_exec.c----------------*/
void		cd_exec(char **p, t_list **env, t_list **exp);

/*----------------ft_dynamic_var.c----------------*/
void		ft_shell_lvl(t_list **env, t_list **exp);

/*----------------ft_echo_exec.c----------------*/
void		echo_exec(char **data);

/*----------------ft_env_exec.c----------------*/
void		ft_env_exec(t_list **env);

/*----------------ft_exec_command.c ----------------*/
void		command_type(t_cmd *cmd, t_list **env, t_list **exp);
void		command_built(t_cmd *cmd, t_list **env, t_list **exp);

/*----------------ft_execution_utils.c----------------*/
t_list		*get_lst_env(t_list *env, char *key);
char		*get_value_env(t_list *env, char *key);
char		**from_lst_to_matrix(t_list *env);

/*----------------ft_exit_exec.c----------------*/
void		exit_exec(char **data_exec);
int			ft_isallnum(char *data);

/*----------------ft_export_exec.c----------------*/
void		export_exec(char **data, t_list **env, t_list **exp);

/*----------------ft_export_utils_two.c----------------*/
int			test_underscord(char *s, char *under, t_list **exp, char **tab);
void		sort_linked_list(t_list **exp);
void		join_case_1(t_list **exp, t_list **env, char **tab);

/*----------------ft_export_utils.c----------------*/
void		export_printer(t_list **exp);
char		**ft_export_joiner(char **tab, char *data, char splited);
int			len_matrix(char **matrix);
void		equals_case_2(t_list **exp, t_list **env, char **tab);
void		equals_case_1(t_list **exp, t_list **env, char **tab);

/*----------------ft_main_exec.c----------------*/
void		ft_exec_cmd(t_cmd *cmd, t_list **env_head, t_list **exp_head);

/*----------------ft_open_files.c----------------*/
int			open_file_redirection(t_list *files, t_files *fd);

/*----------------ft_pipe_redir_utils.c----------------*/
void		open_pipe(int **fds, int num_cmds);
void		close_pipe(int **fds, int num_cmds);
void		ft_open_file_and_dup(t_cmd *cmd, int i, int num_cmds, int **fds);
void		ft_free_fds(int **fds, int num_cmds);
int			isbuiltin(t_cmd *cmd);

/*----------------ft_pwd_exec.c----------------*/
void		pwd_exec(t_list **env);

/*----------------ft_unset_exec.c----------------*/
void		ft_unset_exec(char **data, t_list **env, t_list **exp);

#endif