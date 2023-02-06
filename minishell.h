#ifndef MINISHELL_H
# define MINISHELL_H
# include <readline/history.h>
# include <readline/readline.h>
# include <stdio.h>
# include <stdlib.h>
# include <unistd.h>

//--------------------------UTILS--------------------------
/*linked list struct*/
typedef struct s_list
{
	int				content;
	int				index;
	struct s_list	*next;
}					t_list;


t_list				*ft_lstnew(int content);
t_list				*ft_lstlast(t_list *lst);
void				ft_lstadd_back(t_list **lst, t_list *new);
int					ft_lstsize(t_list *lst);

size_t				ft_strlen(const char *s);
char				*ft_strdup(const char *s1);
char				*ft_strjoin(char const *s1, char const *s2);

//--------------------------EXEC--------------------------
void				echo_exec(char *s, int bool);
void				pwd_exec();

#endif