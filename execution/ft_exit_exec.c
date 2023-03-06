/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_exit_exec.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ael-mouz <ael-mouz@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/02/07 12:16:06 by zmrabet           #+#    #+#             */
/*   Updated: 2023/03/06 23:51:52 by ael-mouz         ###   ########.fr       */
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
	if (!data[1])
		return (1);
	if ((data[1][0] == '-' || data[1][0] == '+') && !data[1][1])
		return (0);
	// kenty nassi hadi : (exit D5) kanet makhwara
	if ((data[1][0] < '0' || data[1][0] > '9'))
		return (0);
	////////////
	while (data[1][j])
	{
		if (data[1][j] < '0' || data[1][j] > '9')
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
	if (bool)
		exit(EXIT_FAILURE);
}

void	exit_exec(char **data_exec)
{
	if (ft_nbr_args(data_exec) > 1)
		ft_exit_er_p("minishell: exit: too many arguments\n", 36, 0);
	if (!ft_isallnum(data_exec))
		ft_exit_er_p("minishell: exit: numeric argument required\n", 43, 1);
	if (data_exec[1])
	{
		if (ft_atoi(data_exec[1]) > 2147483647)
			ft_exit_er_p("minishell: exit: numeric argument required\n", 43, 1);
		if (ft_atoi(data_exec[1]) > 255 || ft_atoi(data_exec[1]) < 0)
			exit(ft_atoi(data_exec[1]) % 256);
		exit(ft_atoi(data_exec[1]));
	}
	else
		exit(EXIT_SUCCESS);
}
