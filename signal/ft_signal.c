/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_signal.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zmrabet <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/02/07 12:39:30 by ael-mouz          #+#    #+#             */
/*   Updated: 2023/03/04 14:24:57 by zmrabet          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

void	sigint_handler(int signum,  siginfo_t *info, void *p)
{
	// struct termios	data;
	(void)p;
	(void)info;
	if (signum == SIGINT)
	{
		// if (tcgetattr(STDIN_FILENO, &data) == -1)
		// {
		// 	perror("tcgetattr");
		// 	exit(1);
		// }
		// data.c_lflag &= ~(ICANON | ECHO | ISIG);
		// tcsetattr(STDIN_FILENO, TCSANOW, &data);
		// if (tcsetattr(STDIN_FILENO, TCSADRAIN, &data) == -1)
		// {
		// 	perror("tcgetattr");
		// 	exit(1);
		// }
		write(1, "\n", 1);
		rl_replace_line("", 0);
		rl_on_new_line();
		rl_redisplay();
		// data.c_lflag |= (ICANON | ECHO | ISIG);
		// if (tcsetattr(STDIN_FILENO, TCSANOW, &data) == -1)
		// {
		// 	perror("tcgetattr");
		// 	exit(1);
		// }
	}
}
