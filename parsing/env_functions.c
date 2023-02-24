/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   env_functions.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ael-mouz <ael-mouz@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/02/07 10:57:53 by zmrabet           #+#    #+#             */
/*   Updated: 2023/02/24 13:43:14 by ael-mouz         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

void	get_env(t_list **head, char **env)
{
	int		i;
	char	**splited;

	i = 0;
	while (env[i])
	{
		splited = ft_split(env[i], '=');
		ft_lstadd_back(head, ft_lstnew(ft_strdup(splited[0]),
				ft_strdup(splited[1])));
		ft_matclear(splited);
		i++;
	}
}
