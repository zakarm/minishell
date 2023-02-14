/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_heredoc.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zmrabet <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/02/14 12:20:35 by zmrabet           #+#    #+#             */
/*   Updated: 2023/02/14 12:41:40 by zmrabet          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

void	ft_heredoc(char *delimiter)
{
	char	*heredoc;

	printf("\nheredoc >");
	heredoc = get_next_line(0);
	while (ft_strcmp(delimiter, heredoc) != 0)
	{
		printf("heredoc > ");
		heredoc = get_next_line(0);
	}
}