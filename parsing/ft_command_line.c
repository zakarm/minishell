/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_command_line.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zmrabet <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/02/17 14:56:51 by ael-mouz          #+#    #+#             */
/*   Updated: 2023/03/09 14:27:55 by zmrabet          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

void	print_linked_list(t_list *head, char *key)
{
	printf("-------------------------------------------------\n");
	printf("|              %11s                      |\n", key);
	printf("-------------------------------------------------\n");
	while (head)
	{
		printf("| %s%20s%s  | %s%20s%s  |\n", YELLOW, head->key, WHITE, GREEN,
			head->value, WHITE);
		head = head->next;
	}
	printf("-------------------------------------------------\n");
}

void	print_linked_cmd(t_cmd *head, char *key)
{
	t_list	*files;
	int		i;

	printf("-------------------------------------------------\n");
	printf("|                  %11s                  |\n", key);
	printf("-------------------------------------------------\n");
	while (head)
	{
		printf("%s|-----------------------------------------------|\n", RED);
		printf("|                  %11s                  |\n", head->key);
		printf("|-----------------------------------------------|\n");
		i = -1;
		while (head->value[++i])
			printf("|%16s%11s%20s|\n", " ", head->value[i], " ");
		printf("|-----------------------------------------------|%s\n", WHITE);
		files = head->files;
		print_linked_list(files, "FILES");
		head = head->next;
		if (head)
			printf("%s%31s⇵\n", RED, "");
	}
	printf("-------------------------------------------------%s\n", WHITE);
}

static void	ft_count_args(t_list **list, int *size)
{
	while ((*list) && ft_strcmp((*list)->key, "<PIPE>"))
	{
		if (!ft_strcmp((*list)->key, "<COMMAND>") || !ft_strcmp((*list)->key,
				"<FLAG>") || !ft_strcmp((*list)->key, "<DOUBLE-Q>")
			|| !ft_strcmp((*list)->key, "<SINGLE-Q>"))
			(*size)++;
		(*list) = (*list)->next;
	}
}

char	**ft_get_table_of_args(t_list **list, t_list **temp, int *size)
{
	char	**tab;
	int		i;

	tab = NULL;
	ft_count_args(list, size);
	tab = malloc(sizeof(char *) * ((*size) + 1));
	if (!tab)
		return (NULL);
	i = 0;
	while ((*temp) && ft_strcmp((*temp)->key, "<PIPE>"))
	{
		if (!ft_strcmp((*temp)->key, "<COMMAND>") || !ft_strcmp((*temp)->key,
				"<FLAG>") || !ft_strcmp((*temp)->key, "<DOUBLE-Q>")
			|| !ft_strcmp((*temp)->key, "<SINGLE-Q>"))
			tab[i++] = ft_strdup((*temp)->value);
		(*temp) = (*temp)->next;
	}
	tab[i] = NULL;
	return (tab);
}

t_cmd	*ft_command_line(t_list *tokens)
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
	tab = ft_get_table_of_args(&list, &temp, &size);
	ft_lstadd_back_cmd(&cmd, ft_lstnew_cmd(ft_strdup("<CMD-LINE>"), tab, size));
	ft_matclear(tab);
	while (list)
	{
		list = list->next;
		temp = list;
		size = 0;
		tab = ft_get_table_of_args(&list, &temp, &size);
		ft_lstadd_back_cmd(&cmd, ft_lstnew_cmd(ft_strdup("<CMD-LINE>"), tab,
				size));
		ft_matclear(tab);
	}
	return (cmd);
}
