/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ael-mouz <ael-mouz@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/02/07 10:58:17 by zmrabet           #+#    #+#             */
/*   Updated: 2023/02/27 05:59:51 by ael-mouz         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MINISHELL_H
# define MINISHELL_H

# include <fcntl.h>
# include <stdio.h>
# include <readline/readline.h>
# include <readline/history.h>
# include <stdlib.h>
# include <unistd.h>

# define BLACK "\033[0;30m"
# define RED "\033[0;31m"
# define GREEN "\033[0;32m"
# define YELLOW "\033[0;33m"
# define BLUE "\033[0;34m"
# define PURPLE "\033[0;35m"
# define CYAN "\033[0;36m"
# define WHITE "\033[0;37m"
# ifndef BUFFER_SIZE
#  define BUFFER_SIZE 42
# endif

//--------------------------UTILS--------------------------
/*linked list struct*/
typedef struct s_list
{
	char			*key;
	char			*value;
	struct s_list	*next;
	struct s_list	*prev;
}					t_list;

/*expend struct*/
typedef struct s_expend
{
	char			*var;
	char			*value;
	char			*ptr;
	char			*e_res;
	int				s;
	int				k;
	int				len;
}					t_expend;

typedef struct s_cmd
{
	char			*key;
	char			**value;
	struct s_list	*files;
	struct s_cmd	*next;
	struct s_cmd	*prev;
}					t_cmd;

typedef struct s_files
{
	int				o_fd_out;
	int				o_fd_in;
	int				fd_out;
	int				fd_in;
}					t_files;

t_list				*ft_lstnew(char *key, char *value);
t_list				*ft_lstlast(t_list *lst);
void				ft_lstadd_back(t_list **lst, t_list *new);
int					ft_lstsize(t_list *lst);

size_t				ft_strlen(const char *s);
char				*ft_strchr(const char *s, int c);
char				*ft_strdup(const char *s1);
char				*ft_strjoin(char const *s1, char const *s2);
char				*ft_substr(char const *s, unsigned int start, size_t len);
char				**ft_split(char const *s, char c);
int					ft_strcmp(char *s1, char *s2);
int					ft_isalnum(int c);
void				ft_matclear(char **s);
int					ft_atoi(const char *str);
char				*ft_itoa(int n);

char				*ft_check_nl(const char *s);
char				*test_zero(char *p);
char				*get_next_line(int fd);

void				ft_putchar_fd(char c, int fd);
void				ft_putstr_fd(char *s, int fd);
void				ft_putendl_fd(char *s, int fd);

char				*ft_strtrim(char const *s1, char const *set);

/* ft_clear.c */
void				ft_lstclear(t_list **lst);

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

//--------------------------EXEC--------------------------
void				echo_exec(char *s, int bool);
void				pwd_exec(t_list **env);
void				exit_exec(void);
void				cd_exec(char **p, t_list **env);
void				unset_exec(t_list **env, t_list **exp, char **cmd);
void				set_env(t_list **env, char *key, char *new_value);
void				main_exec(char **exec_data, t_list **files, t_list **env,
						t_list **exp);
void				export_exec(char **data, t_list **env, t_list **exp);
char				*get_value_env(t_list *env, char *key);
void				ft_shell_lvl(t_list **env);
void				ft_execution(char **exec_data, t_list **env, char **splited,
						t_files *fd);

//--------------------------PARS--------------------------
/* env_functions.c */
void				get_env(t_list **head, char **env);

/* expend_double_q.c */
int					ft_issymbol(char c);
// char				*ft_get_var(char *str, int *i, int *s, int *len);
// char				*ft_get_value(t_list *env, char *var);
// char				*ft_get_string(t_list *env, int *i, char *Q);
char				*ft_get_string(char *temp, t_list *env);
void				ft_expend(t_list **tokens, t_list *env);

/* expend_double_q.c */
char				*ft_get_var_value(t_list *env, char *var);
void				ft_expend_var(t_list **tokens, t_list *env);

/* ft_error_checker_utils_2.c */
int					redir_in_error(t_list *next, t_list *prev);
int					redir_out_error(t_list *next, t_list *prev);
int					pipe_error(t_list *next, t_list *prev);
int					herdoc_error(t_list *next, t_list *prev);
int					append_error(t_list *next, t_list *prev);

/* ft_error_checker_utils.c */
int					ft_double_quotes(char *s);
int					ft_single_quotes(char *s);
void				error_printer(char *data);
void				space_test(t_list **next, t_list **prev);
int					special_char_error(t_list *tokens);

/* ft_error_checker.c */
int					ft_error_checker(t_list *tokens);

/* ft_lexer.c */
void				ft_add_in_list(t_list **tokens_lst, char *key, char *token);
void				ft_lexer(t_list **tokens_lst, char *token);

/* ft_remove.c*/
void				ft_free_node(t_list *temp);
void				ft_remove_node(t_list **tokens, t_list *list);
void				ft_remove(t_list **tokens, char *key);

/* ft_tokenizer_utils.c */
char				*ft_white_space(char *str, int *i);
char				*ft_word(char *str, int *i, char d);
char				*ft_word_(char *str, int *i);
char				*ft_variable(char *str, int *i);

/* ft_tokenizer.c */
char				*ft_special_char(char *str, int *i);
char				*ft_delimiter(char *str, int *i);
int					ft_isspace(char *s);
int					ft_tokenizer(t_list **tokens, char *str);

/* ft_join_nodes.c */
void				ft_join_nodes(t_list **tokens);

/* ft_join_nodes_utils.c */
void				join_double_single_with_etc(t_list **tokens, t_list *lst,
						int *counter);
void				ft_join_delimiter(t_list **tokens);
void				double_sinngle_trimmer(t_list **tokens);

//---------------------------SIGNAL----------------------------
void				sigint_handler(int signum);
void				print_linked_list(t_list *head, char *key);

#endif