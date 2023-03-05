/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ael-mouz <ael-mouz@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/02/07 10:58:17 by zmrabet           #+#    #+#             */
/*   Updated: 2023/03/05 06:13:25 by ael-mouz         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MINISHELL_H
# define MINISHELL_H
# include "execution.h"
# include "sys/ioctl.h"

extern int	g_exit_status;
extern int	g_heredoc_status;
//--------------------------REDIR-------------------------
/* ft_heredoc.c */
void		ft_heredoc(t_list **tokens, t_list *env);

/* ft_lexer_file.c */
void		ft_lexer_file(t_list **tokens, char *key, char *new);

/* ft_command_line.c */
void		print_linked_cmd(t_cmd *head, char *key);
void		print_linked_list(t_list *head, char *key);
char		**ft_get_table_of_args(t_list **list, t_list **temp, int *size);
t_cmd		*ft_command_line(t_list *tokens);

/* ft_open_file.c */
void		ft_files(t_list *tokens, t_cmd **cmd);

//---------------------------SIGNAL----------------------------
void		sigint_handler(int signum);
void		print_linked_list(t_list *head, char *key);

#endif