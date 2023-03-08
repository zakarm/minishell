/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_exit_exec.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ael-mouz <ael-mouz@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/02/07 12:16:06 by zmrabet           #+#    #+#             */
/*   Updated: 2023/03/08 17:37:37 by ael-mouz         ###   ########.fr       */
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

int	ft_isallnum(char *data)
{
	int	j;

	j = 1;
	if (!data)
		return (1);
	if ((data[0] == '-' || data[0] == '+') && !data[1])
		return (0);
	// kenty nassi hadi : (exit D5) kanet makhwara
	if ((data[0] < '0' || data[0] > '9') && data[0] != '-' && data[0] != '+')
		return (0);
	////////////
	while (data[j])
	{
		if (data[j] < '0' || data[j] > '9')
			return (0);
		j++;
	}
	return (1);
}

//"minishell: exit: too many arguments\n"
void	ft_exit_er_p(char *error, int nb, int bool)
{
	write(2, "exit\n", 5);
	write(2, &error[0], nb);
	if (bool != 0)
		exit(EXIT_FAILURE);
}

void	exit_exec(char **data_exec)
{
	g_exit_status = 0;
	if (!ft_isallnum(data_exec[1]))
	{
		ft_exit_er_p("minishell: exit: numeric argument required\n", 43, 1);
	}
	else if (ft_nbr_args(data_exec) > 1)
	{
		ft_exit_er_p("minishell: exit: too many arguments\n", 36, 0);
		g_exit_status = 1;
	}
	else if (data_exec[1])
	{
		if (ft_atoi(data_exec[1]) % 256 > 2147483647 || ft_atoi(data_exec[1]) % 256 < 2147483648)
			ft_exit_er_p("minishell: exit: numeric argument required\n", 43, 1);
		if (ft_atoi(data_exec[1]) > 255 || ft_atoi(data_exec[1]) < 0)
			exit(ft_atoi(data_exec[1]) % 256);
		exit(ft_atoi(data_exec[1]));
	}
	else
		exit(EXIT_SUCCESS);
}
