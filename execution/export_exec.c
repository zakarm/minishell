/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   export_exec.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zmrabet <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/02/13 13:06:34 by zmrabet           #+#    #+#             */
/*   Updated: 2023/02/21 15:11:09 by zmrabet          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int	len_matrix(char **matrix)
{
	int	i;

	i = 0;
	if (!matrix)
		return (i);
	while (matrix[i])
		i++;
	return (i);
}


// void sort_list(t_list* list) 
// { 
//     int swapped; 
//     t_list *ptr1; 
//     t_list *lptr = NULL; 

//     if (list == NULL) 
//         return; 

//     do
//     { 
//         swapped = 0; 
//         ptr1 = list; 

//         while (ptr1->next != lptr) 
//         { 
//             if (strcmp(ptr1->value, ptr1->next->value) > 0) 
//             {  
//                 swap(ptr1, ptr1->next); 
//                 swapped = 1; 
//             } 
//             ptr1 = ptr1->next; 
//         } 
//         lptr = ptr1; 
//     } 
//     while (swapped); 
// }


void	sort_linked_list(t_list **exp)
{
	t_list	*lst;
	t_list	*lstn;
	char	*swap;

	lst = *exp;

	while (lst)
	{
		lstn = *exp;
		while (lstn)
		{
			if (ft_strcmp(lst->key, lstn->key) < 0)
			{
				swap = lst->value;
				lst->value = lstn->value;
				lstn->value = swap;

				swap = lst->key;
				lst->key = lstn->key;
				lstn->key = swap;
			}
			lstn = lstn ->next;
		}
		lst = lst->next;
	}
}

void	export_printer(t_list **exp)
{
	t_list	*lst;

	lst = *exp;
	while (lst)
	{
		if (lst->value)
			printf("declare -x %s = %s\n", lst->key, lst->value);
		lst = lst->next;
	}
}

void	export_exec(char **data, t_list **env, t_list **exp)
{
	int		i;
	int		len_tab;
	char	**tab;

	i = 1;
	tab = NULL;
	sort_linked_list(exp);
	export_printer(exp);
	// if (len_matrix(data) == 1 && !ft_strcmp(data[0], "export"))
	// 	export_printer(exp);
	exit(0);
	while (data[i])
	{
		//printf("%s", data[i]);
		tab = ft_split(data[i], '=');
		if (!tab)
			return ;
		len_tab = len_matrix(tab);
		if (len_matrix(tab) == 2)
			ft_lstadd_back(env, ft_lstnew(ft_strdup(tab[0]),
				ft_strdup(tab[1])));
		ft_lstadd_back(exp, ft_lstnew(ft_strdup(tab[0]), ft_strdup(tab[1])));
		ft_matclear(tab);
		i++;
	}
}