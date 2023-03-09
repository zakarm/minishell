/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_remove.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ael-mouz <ael-mouz@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/02/13 23:47:20 by ael-mouz          #+#    #+#             */
/*   Updated: 2023/03/09 16:41:58 by ael-mouz         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

void	ft_free_node(t_list *temp)
{
	free(temp->key);
	free(temp->value);
	free(temp);
}

void	ft_remove_node(t_list **tokens, t_list *list)
{
	t_list	*temp;

	temp = list;
	if (list->prev && list->next)
	{
		list->prev->next = list->next;
		list->next->prev = list->prev;
		ft_free_node(temp);
	}
	else if (!list->prev && list->next)
	{
		list = list->next;
		list->prev = NULL;
		*tokens = list;
		ft_free_node(temp);
	}
	else
	{
		if (list->prev)
			list->prev->next = NULL;
		else
			*tokens = NULL;
		ft_free_node(temp);
	}
}

void	ft_remove(t_list **tokens, char *key)
{
	t_list	*list;
	t_list	*new;

	list = *tokens;
	new = NULL;
	while (list)
	{
		if (ft_strcmp(list->key, key))
		{
			ft_lstadd_back(&new, ft_lstnew(ft_strdup(list->key),
					ft_strdup(list->value)));
			list = list->next;
		}
		else if (list->next && !ft_strcmp(list->key, key)
			&& !ft_strcmp(list->next->key, "<SPACE>"))
			list = list->next->next;
		else
			list = list->next;
	}
	ft_lstclear(tokens);
	*tokens = new;
}

void	ft_remove_var_q(t_list **tokens)
{
	t_list	*list;
	t_list	*new_list;

	new_list = NULL;
	list = *tokens;
	while (list)
	{
		if (!ft_strcmp(list->key, "<VARIABLE>") && !ft_strcmp(list->value, "$")
			&& list->next && (!ft_strcmp(list->next->key, "<DOUBLE-Q>")
				|| !ft_strcmp(list->next->key, "<SINGLE-Q>")))
			list = list->next;
		ft_add_in_list(&new_list, list->key, list->value);
		list = list->next;
	}
	ft_lstclear(tokens);
	*tokens = new_list;
}
