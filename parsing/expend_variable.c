/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expend_variable.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zmrabet <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/02/09 19:33:31 by ael-mouz          #+#    #+#             */
/*   Updated: 2023/02/16 21:12:42 by zmrabet          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

char	*ft_get_var_value(t_list *env, char *var)
{
	t_list	*head;
	char	*value;

	head = env;
	value = NULL;
	while (env)
	{
		if (!ft_strcmp(&var[1], env->key))
			value = ft_strdup(env->value);
		env = env->next;
	}
	env = head;
	return (value);
}

void	ft_insert_into(t_list **tokens, t_list *list, char **tab)
{
	int		i;
	//t_list	*next;
	//t_list	*prev;
	t_list	*lst;
	t_list	*expanded;

	i = 0;
	expanded= NULL;
	lst  = *tokens;
	// if (!*tokens)
	// {
	// 	*tokens = expanded;
	// 	return ;
	// }
	while (tab[i])
	{
		ft_lexer(&expanded, ft_strdup(tab[i]));
		if (tab[i + 1])
			ft_lexer(&expanded, ft_strdup(" "));
		i++;
	}
	// i = 0;
	// while (lst)
	// {
	// 	if (i == pos)
	// 		break;
	// 	i++;
	// 	lst=lst->next;
	// }
	// // while (expanded)
	// // {
	// // 	printf("%s\n", expanded->value);
	// // 	expanded=expanded->next;
	// // }
	// // exit(0);
	// // printf("%s", lst->key);
	// // exit(0);
	// // if (!lst)
	// // {
	// // 	prev = expanded->prev;
    // //     prev->next = expanded;
    // //     expanded->prev = prev;
	// // 	return ;
	// // }

	// // prev->next = expanded;
	// // 	expanded->prev = prev->next;
		
		
	// prev = lst->prev;
    // // expanded->next = lst;
   	// // expanded->prev = prev;
    // // lst->prev = expanded;
    // if (prev) 
	// {
	// 	prev->next = expanded;
	// 	expanded->prev = prev->next;
	// 	ft_lstlast(expanded)->next = lst->next;
	// 	ft_lstlast(lst)->next = NULL;
	// }
    // else 
	// {
	// 	*tokens = expanded;
	// 	ft_lstlast(expanded)->next = lst->next;
	// 	ft_lstlast(lst)->next = NULL;
			
	// }
	// int		i;
	// t_list	*next;
	// t_list	*prev;

	// i = 0;
	// next = tokens->next;
	// prev = tokens->prev;
	// // free(tokens->key);
	// // free(tokens->value);
	// // free(tokens);
	// // tokens = NULL;
	// while (tab[i])
	// {
	// 	ft_lstadd_back(&lst, );
	// 	ft_lexer(&prev, tab[i]);
	// 	if (tab[i + 1])
	// 		ft_lexer(&prev, " ");
	// 	i++;
	// }
	// ft_remove_node(&tokens, tokens);
	// ft_lstlast(tokens)->next = next;
	//printf("%s\n", ft_lstlast(tokens)->value);
	//printf("%s\n", next->key);
	//ft_remove(&tokens, "<VARIABLE>");
	
	//ft_remove(&tokens, "<VARIABLE>");

	t_list	*temp;

	temp = list;
	if (list->prev && list->next)
	{
		list->prev->next = expanded;
		ft_lstlast(expanded)->next = list->next;
		expanded->prev = list->prev;
		ft_free_node(temp);
	}
	else if (!list->prev && list->next)
	{
		list = expanded;
		ft_lstlast(expanded)->next = list->next;
		list->prev = NULL;
		*tokens = list;
		ft_free_node(temp);
	}
	else
	{
		if (list->prev)
			list->prev->next = NULL;
		else
			*tokens = expanded;
		ft_free_node(temp);
	}
}

void	ft_expend_var(t_list *tokens, t_list *env)
{
	t_list	*list;
	char	*value;
	char	**tab;
	//int		pos;

	list = tokens;
	//pos = 0;
	while (list)
	{
		if (!ft_strcmp(list->key, "<VARIABLE>"))
		{
			// if (list->prev && !ft_strcmp(list->prev->key, "<HERDOC>"))
			// 	return ;
			// if (list->prev && list->prev->prev && !ft_strcmp(list->prev->key,
			// 		"<SPACE>") && !ft_strcmp(list->prev->prev->key, "<HERDOC>"))
			// 	return ;
			value = ft_get_var_value(env, list->value);
			if (value)
			{
				tab = ft_split(value, ' ');
				ft_insert_into(&tokens, list, tab);
				ft_matclear(tab);
				free(value);
			}
		}
		//pos++;
		list = list->next;
	}
}

// void	ft_limatexpandawch(t_list **tokens)
// {
// 	t_list	*data;
// 	data = *tokens;
// 	while (data)
// 	{
// 		if (data && !ft_strcmp(data->key, "<VARIABLE>"))
// 		{
// 			free(data->key);
// 			free(data->value);
// 			data->key = ft_strdup("");
// 			data->value = ft_strdup("");
// 		}
// 		data = data->next;
// 	}
// }