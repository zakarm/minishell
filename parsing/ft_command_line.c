/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_command_line.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ael-mouz <ael-mouz@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/02/17 14:56:51 by ael-mouz          #+#    #+#             */
/*   Updated: 2023/02/20 20:52:46 by ael-mouz         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

t_cmd	*ft_lstnew_cmd(char *key, char **value, int size)
{
	t_cmd	*p;
	int		i;

	p = (t_cmd *)malloc(sizeof(t_cmd));
	if (!p)
		return (NULL);
	i = -1;
	p->value = malloc(sizeof(char *) * size + 1);
	while (value[++i])
		p->value[i] = ft_strdup(value[i]);
	p->value[i] = NULL;
	p->key = key;
	p->next = NULL;
	p->prev = NULL;
	return (p);
}

int	ft_lstsize_cmd(t_cmd *lst)
{
	t_cmd	*ls;
	int		i;

	i = 0;
	ls = lst;
	while (ls)
	{
		ls = ls->next;
		i++;
	}
	return (i);
}

t_cmd	*ft_lstlast_cmd(t_cmd *lst)
{
	int		i;
	int		s;
	t_cmd	*ls;

	ls = lst;
	i = 0;
	s = ft_lstsize_cmd(ls);
	while (ls)
	{
		if (i == s - 1)
			return (ls);
		ls = ls->next;
		i++;
	}
	return (NULL);
}

void	ft_lstadd_back_cmd(t_cmd **lst, t_cmd *new)
{
	t_cmd	*ls;

	if (lst)
	{
		if (*lst == NULL)
			*lst = new;
		else
		{
			ls = ft_lstlast_cmd(*lst);
			ls->next = new;
			new->prev = ls;
		}
	}
}

char	**ft_l(t_list **list, t_list **temp, int *size)
{
	char	**tab;
	char	*trim;
	int		i;

	tab = NULL;
	while ((*list) && ft_strcmp((*list)->key, "<PIPE>"))
	{
		if (!ft_strcmp((*list)->key, "<COMMAND>") || !ft_strcmp((*list)->key,
				"<FLAG>") || !ft_strcmp((*list)->key, "<DOUBLE-Q>")
			|| !ft_strcmp((*list)->key, "<SINGLE-Q>"))
			(*size)++;
		(*list) = (*list)->next;
	}
	tab = malloc(sizeof(char *) * (*size) + 1);
	i = 0;
	while ((*temp) && ft_strcmp((*temp)->key, "<PIPE>"))
	{
		if (!ft_strcmp((*temp)->key, "<COMMAND>") || !ft_strcmp((*temp)->key,
				"<FLAG>") || !ft_strcmp((*temp)->key, "<DOUBLE-Q>")
			|| !ft_strcmp((*temp)->key, "<SINGLE-Q>"))
		{
			if (!ft_strcmp((*temp)->key, "<DOUBLE-Q>"))
			{
				trim = ft_strtrim((*temp)->value, "\"");
				tab[i++] = ft_strdup(trim);
				free(trim);
			}
			else if (!ft_strcmp((*temp)->key, "<SINGLE-Q>"))
			{
				trim = ft_strtrim((*temp)->value, "\'");
				tab[i++] = ft_strdup(trim);
				free(trim);
			}
			else
				tab[i++] = ft_strdup((*temp)->value);
		}
		(*temp) = (*temp)->next;
	}
	tab[i] = NULL;
	return (tab);
}

void	print_linked_cmd(t_cmd *head, char *key)
{
	int	i;

	printf("-------------------------------------------------\n");
	printf("|                  %11s                  |\n", key);
	printf("-------------------------------------------------\n");
	while (head)
	{
		printf("|	%s-----------------------------------%s	|\n", RED, WHITE);
		printf("|	%s|%s          %11s            %s|%s	|\n", RED, PURPLE,
						head->key, RED, WHITE);
		printf("|	%s-----------------------------------%s	|\n", RED, WHITE);
		i = -1;
		while (head->value[++i])
			printf("|	%s|%s        %15s          %s|%s	|\n", RED, PURPLE,
							head->value[i], RED, WHITE);
		printf("|	%s-----------------------------------%s	|\n", RED, WHITE);
		head = head->next;
		if (head)
			printf("|                       ⇵                       |\n");
	}
	printf("-------------------------------------------------\n");
}

void	ft_lstclear_cmd(t_cmd **lst)
{
	t_cmd	*swap;

	if (lst)
	{
		if (*lst)
		{
			while (*lst)
			{
				swap = (*lst)->next;
				free((*lst)->key);
				ft_matclear((*lst)->value);
				free(*lst);
				*lst = swap;
			}
		}
	}
	(*lst) = NULL;
}

void	ft_open_file(t_list *tokens)
{
	t_list	*list;
	t_list	*temp;
	t_cmd	*cmd;
	char	**tab;
	int		size;

	size = 0;
	cmd = NULL;
	list = tokens;
	temp = list;
	tab = ft_l(&list, &temp, &size);
	ft_lstadd_back_cmd(&cmd, ft_lstnew_cmd(ft_strdup("<CMD-LINE>"), tab, size));
	ft_matclear(tab);
	while (list)
	{
		list = list->next;
		temp = list;
		tab = NULL;
		size = 0;
		tab = ft_l(&list, &temp, &size);
		ft_lstadd_back_cmd(&cmd, ft_lstnew_cmd(ft_strdup("<CMD-LINE>"), tab,
					size));
		ft_matclear(tab);
	}
	print_linked_cmd(cmd, "last struct");
	ft_lstclear_cmd(&cmd);
}

// while (list && ft_strcmp(list->key, "<PIPE>"))
// {
// 	if (!ft_strcmp(list->key, "<COMMAND>") || !ft_strcmp(list->key,
// 			"<FLAG>") || !ft_strcmp(list->key, "<DOUBLE-Q>")
// 		|| !ft_strcmp(list->key, "<SINGLE-Q>"))
// 		i++;
// 	list = list->next;
// }
// tab = malloc(sizeof(char *) * i + 1);
// i = 0;
// while (temp && ft_strcmp(temp->key, "<PIPE>"))
// {
// 	if (!ft_strcmp(temp->key, "<COMMAND>") || !ft_strcmp(temp->key,
// 			"<FLAG>") || !ft_strcmp(temp->key, "<DOUBLE-Q>")
// 		|| !ft_strcmp(temp->key, "<SINGLE-Q>"))
// 	{
// 		tab[i++] = ft_strdup(temp->value);
// 		printf("tab[%d] : %s\n", i - 1, tab[i - 1]);
// 	}
// 	temp = temp->next;
// }
// tab[i] = NULL;
// list = list->next;

// int		fd;
// if (!ft_strcmp(list->key, "<FILE-OUT>"))
// {
// 	fd = open(list->value, O_RDWR | O_CREAT | O_TRUNC, 0644);
// 	if (!fd)
// 		return ;
// }
// else if (!ft_strcmp(list->key, "<FILE-A>"))
// {
// 	fd = open(list->value, O_RDWR | O_CREAT | O_APPEND, 0644);
// 	if (!fd)
// 		return ;
// }
// else if (!ft_strcmp(list->key, "<FILE-IN>"))
// {
// 	if (access(list->value, R_OK))
// 		fd = open(list->value, O_RDONLY, 0644);
// 	if (!fd)
// 		return ;
// 	else
// 		return ;
// }