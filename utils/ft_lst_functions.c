/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_lst_functions.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zmrabet <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/02/28 14:23:52 by zmrabet           #+#    #+#             */
/*   Updated: 2023/03/09 22:08:36 by zmrabet          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

void	ft_lstadd_back(t_list **lst, t_list *new)
{
	t_list	*ls;

	if (lst)
	{
		if (*lst == NULL)
			*lst = new;
		else
		{
			ls = ft_lstlast(*lst);
			ls->next = new;
			new->prev = ls;
		}
	}
}

void	ft_lstclear(t_list **lst)
{
	t_list	*swap;

	if (lst)
	{
		if (*lst)
		{
			while (*lst)
			{
				swap = (*lst)->next;
				free((*lst)->key);
				free((*lst)->value);
				free(*lst);
				*lst = swap;
			}
		}
	}
	(*lst) = NULL;
}

t_list	*ft_lstlast(t_list *lst)
{
	int		i;
	int		s;
	t_list	*ls;

	ls = lst;
	i = 0;
	s = ft_lstsize(ls);
	while (ls)
	{
		if (i == s - 1)
			return (ls);
		ls = ls->next;
		i++;
	}
	return (NULL);
}

t_list	*ft_lstnew(char *key, char *value)
{
	t_list	*p;

	p = (t_list *)malloc(sizeof(t_list));
	if (!p)
		return (NULL);
	p->key = key;
	p->value = value;
	p->next = NULL;
	p->prev = NULL;
	return (p);
}

int	ft_lstsize(t_list *lst)
{
	t_list	*ls;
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
