/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_cmd_functions.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zmrabet <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/02/20 19:44:45 by ael-mouz          #+#    #+#             */
/*   Updated: 2023/03/01 09:16:23 by zmrabet          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

t_cmd	*ft_lstnew_cmd(char *key, char **value, int size)
{
	t_cmd	*p;
	int		i;

	p = (t_cmd *)malloc(sizeof(t_cmd));
	if (!p)
		return (NULL);
	i = -1;
	(void)size;
	p->value = malloc(sizeof(char *) * (size + 1));
	if (!p->value)
		return (NULL);
	while (value[++i])
		p->value[i] = ft_strdup(value[i]);
	p->key = key;
	p->value[i] = NULL;
	p->files = NULL;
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
				ft_lstclear(&(*lst)->files);
				free(*lst);
				*lst = swap;
			}
		}
	}
	(*lst) = NULL;
}
