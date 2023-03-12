/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_echo_exec.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zmrabet <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/02/07 11:21:43 by zmrabet           #+#    #+#             */
/*   Updated: 2023/03/12 22:50:14 by zmrabet          ###   ########.fr       */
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
	g_exit_status = 0;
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
		ft_putstr_fd(data[i], 1);
		if (data[i + 1])
			printf(" ");
		i++;
	}
	if (!nl)
		printf("\n");
}
