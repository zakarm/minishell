/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_exit_exec.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zmrabet <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/02/07 12:16:06 by zmrabet           #+#    #+#             */
/*   Updated: 2023/03/09 14:22:46 by zmrabet          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

static int	ft_nbr_args(char **data)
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

int	ft_isallnum(char *data)
{
	int	j;

	j = 1;
	if (!data)
		return (1);
	if ((data[0] == '-' || data[0] == '+') && !data[1])
		return (0);
	if ((data[0] < '0' || data[0] > '9') && data[0] != '-' && data[0] != '+')
		return (0);
	while (data[j])
	{
		if (data[j] < '0' || data[j] > '9')
			return (0);
		j++;
	}
	return (1);
}

long long	ft_atoi_ll(const char *str)
{
	int			sign;
	long long	res;
	int			i;

	sign = 1;
	res = 0;
	i = 0;
	if (!ft_strcmp((char *)str, "-9223372036854775808"))
		return (LLONG_MIN);
	while ((str[i] >= 9 && str[i] <= 13) || str[i] == 32)
		i++;
	if (str[i] == '-' || str[i] == '+')
	{
		if (str[i] == '-')
			sign *= -1;
		i++;
	}
	while (str[i] >= '0' && str[i] <= '9')
	{
		if (res > (LLONG_MAX - (str[i] - '0')) / 10)
			errno = ERANGE;
		res = (str[i] - '0') + (res * 10);
		i++;
	}
	return (res * sign);
}

void	exit_number(char **data_exec)
{
	(void)ft_atoi_ll(data_exec[1]);
	if (errno == ERANGE)
	{
		ft_fprintf(2, "exit\nminishell: exit: ", data_exec[1],
			": numeric argument required\n");
		exit(255);
	}
	if (ft_atoi(data_exec[1]) > 255 || ft_atoi(data_exec[1]) < 0)
	{
		printf("exit\n");
		exit(ft_atoi(data_exec[1]) % 256);
	}
	exit(ft_atoi(data_exec[1]));
}

void	exit_exec(char **data_exec)
{
	g_exit_status = 0;
	if (!ft_isallnum(data_exec[1]))
	{
		ft_fprintf(2, "exit\nminishell: exit: ", data_exec[1],
			": numeric argument required\n");
		exit(255);
	}
	else if (ft_nbr_args(data_exec) > 1)
	{
		g_exit_status = 1;
		ft_fprintf(2, "exit\nminishell : exit :too many arguments\n", NULL, NULL);
	}
	else if (data_exec[1])
		exit_number(data_exec);
	else
		exit(EXIT_SUCCESS);
}
