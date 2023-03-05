/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_signal.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ael-mouz <ael-mouz@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/02/07 12:39:30 by ael-mouz          #+#    #+#             */
/*   Updated: 2023/03/05 05:51:46 by ael-mouz         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

void	sigint_handler(int signum)
{
	
	if (signum == SIGINT)
	{
		g_exit_status = 1;
		write(1, "\n", 1);
		rl_replace_line("", 0);
		rl_on_new_line();
		rl_redisplay();
	}
}
// struct termios	data;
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
//ioctl(STDOUT_FILENO, TIOCGWINSZ, '\n');
// data.c_lflag |= (ICANON | ECHO | ISIG);
// if (tcsetattr(STDIN_FILENO, TCSANOW, &data) == -1)
// {
// 	perror("tcgetattr");
// 	exit(1);
// }