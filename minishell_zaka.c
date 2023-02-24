#include "include/minishell.h"

void	print_linked_list(t_list *head, char *key)
{
	printf("-------------------------------------\n");
	printf("|          %10s               |\n", key);
	printf("-------------------------------------\n");
	while (head)
	{
		printf("| %s%15s%s | %s%15s%s |\n", YELLOW, head->key, WHITE, GREEN,
			head->value, WHITE);
		head = head->next;
	}
	printf("-------------------------------------\n");
}

void	ft_leaks(void)
{
	system("leaks minishell");
}

// int	main(int argc, char **argv, char **env)
// {
// 	char	*prompt;
// 	t_list	*env_head;
// 	t_list	*tokens;
// 	t_list	*exp_head;

// 	prompt = NULL;
// 	env_head = NULL;
// 	exp_head = NULL;
// 	tokens = NULL;
// 	(void)argv;
// 	//atexit(ft_leaks);
// 	signal(SIGINT, sigint_handler);
// 	signal(SIGQUIT, SIG_IGN);
// 	if (argc == 1)
// 	{
// 		get_env(&env_head, env);
// 		get_env(&exp_head, env);
// 		char *data[] = {"export", NULL};
// 		export_exec(data, &env_head, &exp_head);
// 		while (1337)
// 		{
// 			prompt = readline("MINISHELL ❯ ");
// 			add_history(prompt);
// 			if (!prompt)
// 				return (ft_lstclear(&env_head),ft_lstclear(&tokens),
//						free(prompt), 0);
// 			ft_tokenizer(&tokens, prompt);
// 			print_linked_list(tokens, "BEFORE");
// 			ft_lexer_file(&tokens, "<HERDOC>", "<DELIMITER>");
// 			ft_expend_var(&tokens, env_head);
// 			ft_remove(&tokens, "<VARIABLE>");
// 			if (tokens)
// 			{
// 				if (ft_error_checker(tokens))
// 				{
// 					ft_expend(tokens, env_head);
// 					ft_join_nodes(&tokens);
// 					ft_lexer_file(&tokens, "<OUT-REDIR>", "<FILE-OUT>");
// 					ft_lexer_file(&tokens, "<APPEND>", "<FILE-A>");
// 					ft_lexer_file(&tokens, "<IN-REDIR>", "<FILE-IN>");
// 					ft_remove(&tokens, "<SPACE>");
// 				}
// 			}
// 			print_linked_list(tokens, "AFTER");
// 			ft_lstclear(&tokens);
// 			free(prompt);
// 		}
// 		ft_lstclear(&env_head);
// 	}
// 	return (0);
// }
int		g_exit_global;
int	main(int argc, char **argv, char **env)
{
	char	*prompt;
	t_list	*env_head;
	t_list	*tokens;
	t_list	*exp_head;
	t_cmd	*cmd;
	char	*p;

	prompt = NULL;
	env_head = NULL;
	exp_head = NULL;
	tokens = NULL;
	cmd = NULL;
	(void)argv;
	atexit(ft_leaks);
	signal(SIGINT, sigint_handler);
	signal(SIGQUIT, SIG_IGN);
	if (argc == 1)
	{
		get_env(&env_head, env);
		get_env(&exp_head, env);
		g_exit_global = 0;
		//printf("%s\n", get_value_env(env_head, "SHLVL"));
		//char *data[] = {"export", NULL};
		//ft_shlvl_increment(&env_head);
		while (1337)
		{
			p = NULL;
			p = ft_strjoin(ft_strdup(" "), CYAN);
			p = ft_strjoin(p, getenv("USER"));
			if (!g_exit_global)
				p = ft_strjoin(p, GREEN);
			else
				p = ft_strjoin(p, RED);
			p = ft_strjoin(p, " ❯ ");
			p = ft_strjoin(p, WHITE);
			prompt = readline(p);
			free(p);
			// prompt = readline("MINISHELL ❯ ");
			add_history(prompt);
			if (!prompt)
			{
				//printf("exit\n");
				return (ft_lstclear(&env_head), ft_lstclear(&tokens),
					free(prompt), ft_lstclear_cmd(&cmd), ft_lstclear(&exp_head),
					0);
			}
			ft_tokenizer(&tokens, prompt);
			//print_linked_list(tokens, "BEFORE");
			ft_lexer_file(&tokens, "<HERDOC>", "<DELIMITER>");
			ft_expend_var(&tokens, env_head);
			ft_remove(&tokens, "<VARIABLE>");
			if (tokens)
			{
				if (ft_error_checker(tokens))
				{
					g_exit_global = 0;
					ft_expend(tokens, env_head);
					ft_join_nodes(&tokens);
					ft_lexer_file(&tokens, "<OUT-REDIR>", "<FILE-OUT>");
					ft_lexer_file(&tokens, "<APPEND>", "<FILE-A>");
					ft_lexer_file(&tokens, "<IN-REDIR>", "<FILE-IN>");
					ft_trim_double_and_single(&tokens);
					if (tokens)
						ft_remove(&tokens, "<SPACE>");
					//print_linked_list(tokens, "AFTER");
					cmd = ft_command_line(tokens);
					//print_linked_cmd(cmd, "last struct");
					if (cmd->value[0])
						main_exec(cmd->value, &env_head, &exp_head);
				}
				else
					g_exit_global = 1;
			}
			//export_exec(cmd->value, &env_head, &exp_head);
			ft_lstclear_cmd(&cmd);
			ft_lstclear(&tokens);
			free(prompt);
		}
		ft_lstclear(&env_head);
		ft_lstclear(&exp_head);
	}
	return (0);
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
