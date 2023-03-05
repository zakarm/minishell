/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_exit_exec.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zmrabet <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/02/07 12:16:06 by zmrabet           #+#    #+#             */
/*   Updated: 2023/03/05 05:14:02 by zmrabet          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

int	ft_nbr_args(char **data)
{
	int	i;
	int	k;

	k = 0;
	i = 1;
	while (data[i])
	{
		k++;
		i++;
	}
	return (k);
}

int	ft_isallnum(char **data)
{
	int	j;

	j = 1;
	if ((data[1][0] == '-' || data[1][0] == '+') && !data[1][1])
		return (0);
	while (data[1][j])
	{
		if (data[1][j] < '0' || data[1][j] > '9')
			return (0);
		j++;
	}
	return (1);
}

void	exit_exec(char **data_exec)
{
	if (ft_nbr_args(data_exec) > 1)
	{
		write(2, "exit\n", 5);
		write(2, "minishell: exit: too many arguments\n", 36);
		exit(EXIT_FAILURE);
	}
	if (!ft_isallnum(data_exec))
	{
		write(2, "exit\n", 5);
		write(2, "minishell: exit: numeric argument required\n", 43);
		exit(EXIT_FAILURE);
	}
	if (data_exec[1])
	{
		if (ft_atoi(data_exec[1]) > 2147483647)
		{
			write(2, "exit\n", 5);
			write(2, "minishell: exit: numeric argument required\n", 43);
			exit(EXIT_FAILURE);
		}
		if (ft_atoi(data_exec[1]) > 255 || ft_atoi(data_exec[1]) < 0)
		{
			printf("%ld", ft_atoi(data_exec[1]));
			exit(ft_atoi(data_exec[1]) % 256);
		}
		exit(ft_atoi(data_exec[1]));
	}
	else
		exit(EXIT_SUCCESS);
}
