/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zmrabet <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/02/07 10:58:17 by zmrabet           #+#    #+#             */
/*   Updated: 2023/03/09 22:11:12 by zmrabet          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MINISHELL_H
# define MINISHELL_H
# include "execution.h"
# include "sys/ioctl.h"

extern int	g_exit_status;

//--------------------------PRINT-------------------------
void		print_linked_cmd(t_cmd *head, char *key);
void		print_linked_list(t_list *head, char *key);
//---------------------------SIGNAL----------------------------
void		sigint_handler(int signum);
void		signals_(void);

#endif