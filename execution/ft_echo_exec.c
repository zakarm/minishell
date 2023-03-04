/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_echo_exec.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zmrabet <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/02/07 11:21:43 by zmrabet           #+#    #+#             */
/*   Updated: 2023/03/04 13:35:01 by zmrabet          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

static int	isflagnl(char *s)
{
	int	i;

	i = 0;
	while (s[i] && s[i] == 'n')
		i++;
	if ((int)ft_strlen(s) == i && ft_strlen(s) > 0)
		return (1);
	return (0);
}

void	echo_exec(char **data)
{
	int	i;
	int	nl;

	i = 1;
	nl = 0;
	while (data[i] && data[i][0] == '-')
	{
		if (isflagnl(&data[i][1]))
			nl = 1;
		else
			break ;
		i++;
	}
	while (data[i])
	{
		printf("%s", data[i]);
		if (data[i + 1])
			printf(" ");
		i++;
	}
	if (!nl)
		printf("\n");
}
