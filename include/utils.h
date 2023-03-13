/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ael-mouz <ael-mouz@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/02/28 14:21:30 by zmrabet           #+#    #+#             */
/*   Updated: 2023/03/13 01:44:03 by ael-mouz         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef UTILS_H
# define UTILS_H

# include <stdio.h>
# include <dirent.h>
# include <errno.h>
# include <fcntl.h>
# include <libgen.h>
# include <limits.h>
# include <readline/history.h>
# include <readline/readline.h>
# include <signal.h>
# include <stdlib.h>
# include <sys/ioctl.h>
# include <sys/wait.h>
# include <time.h>
# include <unistd.h>

# define BLACK "\001\e[0;30m\002"
# define RED "\001\e[0;31m\002"
# define GREEN "\001\e[0;32m\002"
# define YELLOW "\001\e[0;33m\002"
# define BLUE "\001\e[0;34m\002"
# define PURPLE "\001\e[0;35m\002"
# define CYAN "\001\e[0;36m\002"
# define WHITE "\001\e[0;37m\002"
# define NL "\001\n\002"

//--------------------------------UTILS--------------------------------

/*----------------linked list struct----------------*/
typedef struct s_list
{
	char			*key;
	char			*value;
	struct s_list	*next;
	struct s_list	*prev;
}					t_list;

/*----------------expend struct----------------*/
typedef struct s_cmd
{
	char			*key;
	char			**value;
	struct s_list	*files;
	struct s_cmd	*next;
	struct s_cmd	*prev;
}					t_cmd;

/*----------------file struct----------------*/
typedef struct s_files
{
	int				fd_out;
	int				fd_in;
}					t_files;

/*----------------info fd struct----------------*/
typedef struct s_info
{
	pid_t			*pid;
	int				**fds;
	int				num_cmds;
	int				i;
}					t_info;

/*----------------main prompt struct----------------*/
typedef struct s_main
{
	struct winsize	w;
	struct tm		*tm;
	time_t			t;
	FILE			*fp;
	char			time_str[20];
	char			cwd[1024];
	char			buf[1024];
	char			*dir;
	char			*prompt;
}					t_main;

/*----------------ft_lst_functions.c----------------*/
t_list				*ft_lstnew(char *key, char *value);
t_list				*ft_lstlast(t_list *lst);
void				ft_lstadd_back(t_list **lst, t_list *new);
int					ft_lstsize(t_list *lst);
void				ft_lstclear(t_list **lst);

/*----------------ft_cmd_functions.c----------------*/
t_cmd				*ft_lstnew_cmd(char *key, char **value, int size);
t_cmd				*ft_lstlast_cmd(t_cmd *lst);
int					ft_lstsize_cmd(t_cmd *lst);
void				ft_lstadd_back_cmd(t_cmd **lst, t_cmd *new);
void				ft_lstclear_cmd(t_cmd **lst);

/*----------------ft_str_functions*.c----------------*/
size_t				ft_strlen(const char *s);
char				*ft_strchr(const char *s, int c);
char				*ft_strdup(const char *s1);
char				*ft_strjoin(char const *s1, char const *s2);
char				*ft_substr(char const *s, unsigned int start, size_t len);
int					ft_strcmp(char *s1, char *s2);
void				ft_matclear(char **s);
int					ft_isalnum(int c);
char				*ft_strnstr(const char *big, const char *little,
						size_t len);

/*----------------ft_cast_functions.c----------------*/
long				ft_atoi(const char *str);
char				*ft_itoa(int n);
int					len_char(char *data, char c);

/*----------------ft_puts.c----------------*/
void				ft_putchar_fd(char c, int fd);
void				ft_putstr_fd(char *s, int fd);
void				ft_putendl_fd(char *s, int fd);
void				ft_putnbr_fd(int n, int fd);

/*----------------ft_split.c----------------*/
char				**ft_split(char const *s, char c);

/*----------------ft_strtrim.c----------------*/
char				*ft_strtrim(char const *s1, char const *set);

/*----------------ft_print_in_stderr.c----------------*/
void				ft_fprintf(int fd, char *s1, char *s2, char *s3);

#endif