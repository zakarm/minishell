/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_remove.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ael-mouz <ael-mouz@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/02/13 23:47:20 by ael-mouz          #+#    #+#             */
/*   Updated: 2023/02/13 23:48:17 by ael-mouz         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

void	ft_free_node(t_list *temp)
{
	free(temp->key);
	free(temp->value);
	free(temp);
}

void	ft_remove_node(t_list **tokens, t_list *temp, t_list *list)
{
	if ((list)->prev && (list)->next)
	{
		temp = list;
		(list)->prev->next = (list)->next;
		(list)->next->prev = (list)->prev;
		ft_free_node(temp);
	}
	else if (!(list)->prev && (list)->next)
	{
		temp = list;
		list = (list)->next;
		(list)->prev = NULL;
		*tokens = list;
		ft_free_node(temp);
	}
	else
	{
		temp = list;
		if (list->prev)
			list->prev->next = NULL;
		else
			*tokens = NULL;
		ft_free_node(temp);
	}
}

void	ft_remove(t_list **tokens, char *p)
{
	t_list	*list;
	t_list	*temp= NULL;

	list = *tokens;
	while (list)
	{
		if (!ft_strcmp((list)->key, p))
			ft_remove_node(tokens, temp, list);
		list = (list)->next;
	}
}
