/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zmrabet <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/02/06 09:44:39 by ael-mouz          #+#    #+#             */
/*   Updated: 2023/02/19 16:41:47 by zmrabet          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	print_linked_list(t_list *head)
{
	printf("-------------------------------------\n");
	while (head)
	{
		printf("| %s%15s%s | %s%15s%s |\n", YELLOW, head->key, WHITE, GREEN,
				head->value, WHITE);
		head = head->next;
	}
	printf("-------------------------------------\n");
}

int	main(int argc, char **argv, char **env)
{
	char	*prompt;
	t_list	*env_head;
	t_list	*tokens;

	prompt = NULL;
	env_head = NULL;
	tokens = NULL;
	(void)argc;
	(void)argv;
	signal(SIGINT, sigint_handler);
	// signal(SIGQUIT, SIG_IGN);
	
	// char *exec_data[] = {"ls", "-la", NULL};
	get_env(&env_head, env);
    // main_exec(exec_data, env_head);
	// exit(1);
	while (1337)
	{
		prompt = readline("MINISHELL ❯ ");
		add_history(prompt);
		if (!prompt)
			return (0);
		//ft_heredoc("data");
		ft_tokenizer(&tokens, prompt);
		ft_lexer_file(&tokens, "<HERDOC>", "<DELIMITER>");
		//ft_expend_var(tokens, env_head);
		ft_expend_var_2(&tokens, env_head);
		//ft_remove(&tokens, "<VARIABLE>");
		if (tokens)
		{
			if (ft_error_checker(tokens))
			{
				print_linked_list(tokens);
				ft_expend(tokens, env_head);
				ft_join_nodes(&tokens);
				ft_lexer_file(&tokens, "<OUT-REDIR>", "<FILE-OUT>");
				ft_lexer_file(&tokens, "<APPEND>", "<FILE-A>");
				ft_lexer_file(&tokens, "<IN-REDIR>", "<FILE-IN>");
				ft_remove(&tokens, "<SPACE>");
				print_linked_list(tokens);
				// ft_open_file(tokens, "<FILE-OUT>", 1024);
				// ft_open_file(tokens, "<FILE-A>", 8);
			}
			ft_lstclear(&tokens);
			free(prompt);
		}
		system("leaks minishell");
	}
	ft_lstclear(&env_head);
}

// char	*ft_prompt(void)
// {
// 	char	*prompt;

// 	// char	*cwd;
// 	// char	*dir;
// 	// cwd = getcwd(0, 0);
// 	// if (!cwd)
// 	// 	cwd = ft_strdup("/minishell");
// 	// dir = ft_strdup(Cyan);
// 	// dir = ft_strjoin(dir, " ~");
// 	// dir = ft_strjoin(dir, cwd);
// 	// dir = ft_strjoin(dir, Green);
// 	// dir = ft_strjoin(dir, " ❯ ");
// 	// dir = ft_strjoin(dir, White);
// 	prompt = readline("MINISHELL ❯ ");
// 	add_history(prompt);
// 	//prompt allocated
// 	// free(dir);
// 	// free(cwd);
// 	return (prompt);
// }
