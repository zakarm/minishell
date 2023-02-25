/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_command_line.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ael-mouz <ael-mouz@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/02/17 14:56:51 by ael-mouz          #+#    #+#             */
/*   Updated: 2023/02/25 15:29:30 by ael-mouz         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

void	print_l(t_list *files)
{
	t_list	*list;

	list = files;
	if (list)
	{
		while (list)
		{
			printf("|	%s|%s %14s | %14s %s|%s	|\n", RED, PURPLE, list->key,
				list->value, RED, WHITE);
			list = list->next;
		}
		printf("|	%s-----------------------------------%s	|\n", RED, WHITE);
	}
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
		printf("|	%s-----------------------------------%s	|\n", RED, WHITE);
		printf("|	%s|%s          %11s            %s|%s	|\n", RED, PURPLE,
			head->key, RED, WHITE);
		printf("|	%s-----------------------------------%s	|\n", RED, WHITE);
		i = -1;
		while (head->value[++i])
			printf("|	%s|%s        %15s          %s|%s	|\n", RED, PURPLE,
				head->value[i], RED, WHITE);
		printf("|	%s-----------------------------------%s	|\n", RED, WHITE);
		files = head->files;
		print_l(files);
		head = head->next;
		if (head)
			printf("|                       ⇵                       |\n");
	}
	printf("-------------------------------------------------\n");
}

void	ft_trim_double_and_single(t_list **tokens)
{
	t_list	*list;
	char	*trim;

	list = *tokens;
	while (list)
	{
		if (!ft_strcmp(list->key, "<DOUBLE-Q>"))
		{
			trim = ft_strtrim(list->value, "\"");
			free(list->value);
			list->value = ft_strdup(trim);
			free(trim);
		}
		else if (!ft_strcmp(list->key, "<SINGLE-Q>"))
		{
			trim = ft_strtrim(list->value, "\'");
			free(list->value);
			list->value = ft_strdup(trim);
			free(trim);
		}
		list = list->next;
	}
}

char	**ft_get_table_of_args(t_list **list, t_list **temp, int *size)
{
	char	**tab;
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
	tab = malloc(sizeof(char *) * ((*size) + 1));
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
