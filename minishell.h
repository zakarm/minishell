/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zmrabet <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/02/07 10:58:17 by zmrabet           #+#    #+#             */
/*   Updated: 2023/02/07 12:19:08 by zmrabet          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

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
	char			*key;
	char			*value;
	struct s_list	*next;
}					t_list;


t_list				*ft_lstnew(char *key, char *value);
t_list				*ft_lstlast(t_list *lst);
void				ft_lstadd_back(t_list **lst, t_list *new);
int					ft_lstsize(t_list *lst);

size_t				ft_strlen(const char *s);
char				*ft_strdup(const char *s1);
char				*ft_strjoin(char const *s1, char const *s2);
char    			**ft_split(char const *s, char c);
int					ft_strcmp(char *s1, char *s2);

//--------------------------EXEC--------------------------
void				echo_exec(char *s, int bool);
void				pwd_exec();
void 				exit_exec();

//--------------------------PARS--------------------------
void 				get_env(t_list **head, char **env);
char				*get_value_by_key(t_list *env, char *str);
void				set_value(t_list **env, t_list *new);

#endif