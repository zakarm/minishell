/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_lstnew.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zmrabet <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/02/07 10:57:58 by zmrabet           #+#    #+#             */
/*   Updated: 2023/02/09 15:56:05 by zmrabet          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

t_list	*ft_lstnew(char *key, char *value)
{
	t_list *p;

	p = (t_list *)malloc(sizeof(t_list));
	if (!p)
		return (NULL);
	p->key = key;
	p->value = value;
	p->next = NULL;
	p->value = NULL;
	return (p);
}
