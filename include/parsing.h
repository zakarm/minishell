/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ael-mouz <ael-mouz@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/02/28 14:19:54 by zmrabet           #+#    #+#             */
/*   Updated: 2023/03/13 00:40:41 by ael-mouz         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PARSING_H
# define PARSING_H

# include "utils.h"
//--------------------------------PARS--------------------------------

/*----------------ft_command_line_file.c----------------*/
void	ft_files(t_list *tokens, t_cmd **cmd);
void	ft_free_prompt(t_cmd **cmd, t_list **tokens, char *prompt, char *str);

/*----------------ft_command_line.c----------------*/
char	**ft_get_table_of_args(t_list **list, t_list **temp, int *size);
t_cmd	*ft_command_line(t_list *tokens);

/*----------------ft_env_functions.c----------------*/
void	get_env(t_list **head, char **env);
void	set_env(t_list **env, char *key, char *new_value);

/*----------------ft_error_checker_utils_2.c----------------*/
int		redir_in_out_error(t_list *next, t_list *prev, char *redir_test,
			char *not_this);
int		pipe_error(t_list *next, t_list *prev);
int		herdoc_error(t_list *next, t_list *prev);
int		append_error(t_list *next, t_list *prev);

/*----------------ft_error_checker_utils.c----------------*/
int		ft_double_quotes(char *s);
int		ft_single_quotes(char *s);
void	error_printer(char *data);
void	space_test(t_list **next, t_list **prev);
int		special_char_error(t_list *tokens);

/*----------------ft_error_checker.c----------------*/
int		ft_error_checker(t_list *tokens);

/*----------------ft_expend_double_q.c----------------*/
char	*ft_get_string(char *temp, t_list *env);
void	ft_expend(t_list **tokens, t_list *env);

/*----------------ft_expend_variable.c----------------*/
void	ft_expend_var(t_list **tokens, t_list *env);

/*----------------ft_heredoc.c----------------*/
int		ft_heredoc(t_list **tokens, t_list *env);

/*----------------ft_join_delimiter.c----------------*/
void	ft_join_delimiter(t_list **tokens);
void	ft_trim_double_and_single(t_list **tokens);

/*----------------ft_join_nodes_utils.c----------------*/
void	join_double_single_with_etc(t_list **tokens, t_list *lst, int *counter);

/*----------------ft_join_nodes.c----------------*/
void	ft_join_nodes(t_list **tokens);

/*----------------ft_lexer.c----------------*/
void	ft_add_in_list(t_list **tokens_lst, char *key, char *token);
void	ft_lexer(t_list **tokens_lst, char *token);
void	ft_lexer_file(t_list **tokens, char *key, char *new);
void	ft_delimeter_expend(t_list **tokens);

/*----------------ft_remove.c----------------*/
void	ft_free_node(t_list *temp);
void	ft_remove_node(t_list **tokens, t_list *list);
void	ft_remove(t_list **tokens, char *key);
void	ft_remove_var_q(t_list **tokens);

/*----------------ft_tokenizer_utils.c----------------*/
int		ft_issymbol(char c);
char	*ft_white_space(char *str, int *i);
char	*ft_word(char *str, int *i, char d);
char	*ft_word_(char *str, int *i);
char	*ft_variable(char *str, int *i);

/*----------------ft_tokenizer.c----------------*/
char	*ft_special_char(char *str, int *i);
char	*ft_delimiter(char *str, int *i);
int		ft_isspace(char *s);
int		ft_tokenizer(t_list **tokens, char *str);

#endif