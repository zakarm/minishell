/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zmrabet <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/02/07 10:58:17 by zmrabet           #+#    #+#             */
/*   Updated: 2023/02/28 15:48:36 by zmrabet          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MINISHELL_H
# define MINISHELL_H
# include "execution.h"

//--------------------------REDIR-------------------------
/* ft_heredoc.c */
void				ft_heredoc(t_list **tokens, t_list *env);

/* ft_lexer_file.c */
void				ft_lexer_file(t_list **tokens, char *key, char *new);

/* ft_command_line_utils.c */
t_cmd				*ft_lstnew_cmd(char *key, char **value, int size);
int					ft_lstsize_cmd(t_cmd *lst);
t_cmd				*ft_lstlast_cmd(t_cmd *lst);
void				ft_lstadd_back_cmd(t_cmd **lst, t_cmd *new);
void				ft_lstclear_cmd(t_cmd **lst);

/* ft_command_line.c */
void				print_linked_cmd(t_cmd *head, char *key);
char				**ft_get_table_of_args(t_list **list, t_list **temp,
						int *size);
void				ft_trim_double_and_single(t_list **tokens);
t_cmd				*ft_command_line(t_list *tokens);

/* ft_open_file.c */
void				ft_files(t_list *tokens, t_cmd **cmd);




// void				double_sinngle_trimmer(t_list **tokens);

//---------------------------SIGNAL----------------------------
void				sigint_handler(int signum);
void				print_linked_list(t_list *head, char *key);

#endif