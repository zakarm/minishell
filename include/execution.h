/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execution.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ael-mouz <ael-mouz@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/02/28 14:18:47 by zmrabet           #+#    #+#             */
/*   Updated: 2023/03/03 21:23:47 by ael-mouz         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef EXECUTION_H
# define EXECUTION_H

# include "parsing.h"

//--------------------------EXEC--------------------------
void	echo_exec(char **data);
void	pwd_exec(t_list **env);
void	exit_exec(void);
void	cd_exec(char **p, t_list **env);
void	ft_unset_exec(char **data, t_list **env, t_list **exp);
void	main_exec(char **exec_data, t_list **files, t_list **env, t_list **exp);
void	export_exec(char **data, t_list **env, t_list **exp);
char	*get_value_env(t_list *env, char *key);
void	ft_shell_lvl(t_list **env, t_list **exp);
void	ft_execution(char **exec_data, t_list **env, char **splited);
void	ft_env_exec(t_list **env);
t_list	*get_lst_env(t_list *env, char *key);
char	**ft_export_joiner(char **tab, char *data, char splited);
void	export_printer(t_list **exp);
int		len_matrix(char **matrix);
int		open_file_redirection(t_list *files, t_files *fd);
void	ft_exec_cmd(t_cmd *cmd, t_list **env_head, t_list **exp_head);
char	**from_lst_to_matrix(t_list *env);
void	equals_case_2(t_list **exp, t_list **env, char **tab);
void	join_case_1(t_list **exp, t_list **env, char **tab);
void	equals_case_1(t_list **exp, t_list **env, char **tab);
void	sort_linked_list(t_list **exp);
void	command_type(t_cmd *cmd, t_list **env, t_list **exp);

#endif