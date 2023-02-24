# minishell

Export:
*   export -> "declare ...", sorter, dynamic env (SHLVL, PWD, OLDPWD, )
*   export a ==> export(), a
    export a= ==> declare -x b="", env b=
    export a="" ==> declare -x b=""
    export a+="55" ==> 
    export a

cd:
*   HOME NOT SET
*   parent deleted

unset:
*   _= doesn't delete

echo:
*   -n -n -n -n, -nnnnnnn -nnnnnn same ==> -n

pwd:
*   parent deleted (dots app)

exit:
*   bash-3.2$ exit 1 2 
``` sh
    bash-3.2$ echo $?
    0
    bash-3.2$ lksdjgldksfgj
    bash: lksdjgldksfgj: command not found
    bash-3.2$ echo $?
    127
    bash-3.2$ <ENTER> 
    bash-3.2$ <ENTER> 
    bash-3.2$ <ENTER> 
    bash-3.2$ echo $?
    0
    bash-3.2$ <Ctrl + C>
    bash-3.2$ <Ctrl + C>
    bash-3.2$ <Ctrl + C>
    bash-3.2$ <Ctrl + C>
    bash-3.2$ <Ctrl + C>
    bash-3.2$ echo $?
    1
    bash-3.2$ sleep 10
    ^C
    bash-3.2$ echo $?
    130
```



```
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

int	main(int argc, char **argv, char **env)
{
	char	*prompt;
	t_list	*env_head;
	t_list	*tokens;

	prompt = NULL;
	env_head = NULL;
	tokens = NULL;
	(void)argv;
	atexit(ft_leaks);
	signal(SIGINT, sigint_handler);
	signal(SIGQUIT, SIG_IGN);
	if (argc == 1)
	{
		get_env(&env_head, env);
		while (1337)
		{
			prompt = readline("MINISHELL ❯ ");
			add_history(prompt);
			if (!prompt)
				return (ft_lstclear(&env_head), free(prompt), 0);
			ft_tokenizer(&tokens, prompt);
			print_linked_list(tokens, "BEFORE");
			ft_lexer_file(&tokens, "<HERDOC>", "<DELIMITER>");
			ft_expend_var(&tokens, env_head);
			ft_remove(&tokens, "<VARIABLE>");
			if (tokens)
			{
				if (ft_error_checker(tokens))
				{
					ft_expend(tokens, env_head);
					ft_join_nodes(&tokens);
					ft_lexer_file(&tokens, "<OUT-REDIR>", "<FILE-OUT>");
					ft_lexer_file(&tokens, "<APPEND>", "<FILE-A>");
					ft_lexer_file(&tokens, "<IN-REDIR>", "<FILE-IN>");
					ft_remove(&tokens, "<SPACE>");
				}
			}
			print_linked_list(tokens, "AFTER");
			ft_lstclear(&tokens);
			free(prompt);
		}
		ft_lstclear(&env_head);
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
```