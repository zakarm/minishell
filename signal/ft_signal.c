/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_signal.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zmrabet <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/02/07 12:39:30 by ael-mouz          #+#    #+#             */
/*   Updated: 2023/03/05 04:13:25 by zmrabet          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

void	sigint_handler(int signum)
{
	// struct termios	data;	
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
		g_exit_status = 130;
		write(1, "\n", 1);
		//ioctl(STDOUT_FILENO, TIOCGWINSZ, '\n');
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
