/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ael-mouz <ael-mouz@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/02/14 12:03:34 by zmrabet           #+#    #+#             */
/*   Updated: 2023/02/24 13:43:14 by ael-mouz         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

char	*ft_check_nl(const char *s)
{
	char	*st;

	st = (char *)s;
	while (*st != '\n')
	{
		if (*st == '\0')
			return (NULL);
		st++;
	}
	return (st);
}

char	*test_zero(char *p)
{
	if (p[0] == '\0')
	{
		free(p);
		return (NULL);
	}
	else
		return (p);
}
