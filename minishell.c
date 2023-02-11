/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zmrabet <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/02/06 09:44:39 by ael-mouz          #+#    #+#             */
/*   Updated: 2023/02/12 00:31:32 by zmrabet          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	print_linked_list(t_list *head)
{
	printf("-------------------------------------\n");
	while (head)
	{
		printf("| %s%15s%s | %s%15s%s |\n", Yellow, head->key, White, Green,
				head->value, White);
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
	(void)argc;
	(void)argv;
	signal(SIGINT, sigint_handler);
	get_env(&env_head, env);
	while (1337)
	{
		prompt = readline("MINISHELL ❯ ");
		add_history(prompt);
		if (!prompt)
			return (0);
		ft_tokenizer(&tokens, prompt);
		if (ft_error_checker(tokens))
		{
			print_linked_list(tokens);
			ft_expend_var(tokens, env_head);
			ft_expend(tokens, env_head);
			print_linked_list(tokens);
		}
		ft_lstclear(&tokens);
		free(prompt);
		// system("leaks minishell");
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

int	main(int argc, char **argv, char **env)
{
	char *prompt;
	t_list *env_head;
	t_list *tokens;

	prompt = NULL;
	(void)argc;
	(void)argv;
	signal(SIGINT, sigint_handler);
	get_env(&env_head, env);
	while (1337)
	{
		prompt = readline("MINISHELL ❯ ");
		add_history(prompt);
		if (!prompt)
			return (0);
		ft_tokenizer(&tokens, prompt);
		if (ft_error_checker(tokens))
		{
			print_linked_list(tokens);
			// print_linked_list(env_head);
			ft_expend(tokens, env_head);
			print_linked_list(tokens);
		}
		ft_lstclear(&tokens);
		//error free in this linked list 45 leaks
		free(prompt);
		//system("leaks minishell");
	}
	ft_lstclear(&env_head);
}