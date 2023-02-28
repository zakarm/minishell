/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execution.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zmrabet <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/02/28 14:18:47 by zmrabet           #+#    #+#             */
/*   Updated: 2023/02/28 15:48:28 by zmrabet          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef EXECUTION_H
# define EXECUTION_H

# include "parsing.h"

//--------------------------EXEC--------------------------
void				echo_exec(char **data);
void				pwd_exec(t_list **env);
void				exit_exec(void);
void				cd_exec(char **p, t_list **env);
void				unset_exec(t_list **env, t_list **exp, char **cmd);
void				set_env(t_list **env, char *key, char *new_value);
void				main_exec(char **exec_data, t_list **files, t_list **env,
						t_list **exp);
void				export_exec(char **data, t_list **env, t_list **exp);
char				*get_value_env(t_list *env, char *key);
void				ft_shell_lvl(t_list **env, t_list **exp);
void				ft_execution(char **exec_data, t_list **env, char **splited,
						t_files *fd);
void				ft_env_exec(t_list **env);

#endif