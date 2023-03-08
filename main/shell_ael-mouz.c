/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   shell_ael-mouz.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ael-mouz <ael-mouz@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/02/20 23:22:48 by ael-mouz          #+#    #+#             */
/*   Updated: 2023/03/08 15:30:22 by ael-mouz         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

void	ft_leaks(void)
{
	int		i;
	char	*p;
	char	*pe;

	i = getpid();
	p = ft_itoa(i);
	pe = ft_strjoin(ft_strdup("leaks "), p);
	system(pe);
	free(pe);
	free(p);
}

char	*ft_prompt_name(void)
{
	char	*p;
	char	*cwd;
	char	*exit;

	exit = ft_itoa(g_exit_status);
	p = NULL;
	cwd = getcwd(0, 0);
	if (!cwd)
		cwd = ft_strdup("∅/");
	p = ft_strjoin(ft_strdup("\001\002 "), CYAN);
	p = ft_strjoin(p, cwd);
	if (!g_exit_status)
		p = ft_strjoin(p, GREEN);
	else
		p = ft_strjoin(p, RED);
	p = ft_strjoin(p, " | ");
	p = ft_strjoin(p, exit);
	p = ft_strjoin(p, " \001❯\002 ");
	p = ft_strjoin(p, WHITE);
	free(cwd);
	free(exit);
	return (p);
}

t_cmd	*ft_pase_token(t_list **tokens, t_list *env_head)
{
	t_cmd	*cmd;

	cmd = NULL;
	// print_linked_list(*tokens, "BEFORE");
	ft_remove_var_q(tokens);
	ft_lexer_file(tokens, "<HERDOC>", "<DELIMITER>");
	ft_delimeter_expend(tokens);
	ft_trim_double_and_single(tokens);
	ft_join_delimiter(tokens);
	if (!ft_heredoc(tokens, env_head))
		return (NULL);
	ft_expend_var(tokens, env_head);
	ft_remove(tokens, "<VARIABLE>");
	ft_expend(tokens, env_head);
	ft_join_nodes(tokens);
	ft_lexer_file(tokens, "<OUT-REDIR>", "<FILE-OUT>");
	ft_lexer_file(tokens, "<APPEND>", "<FILE-A>");
	ft_lexer_file(tokens, "<IN-REDIR>", "<FILE-IN>");
	ft_remove(tokens, "<SPACE>");
	// print_linked_list(*tokens, "AFTER");
	cmd = ft_command_line(*tokens);
	ft_files(*tokens, &cmd);
	// print_linked_cmd(cmd, "last struct");
	return (cmd);
}

void	ft_free_prompt(t_cmd **cmd, t_list **tokens, char *prompt, char *str)
{
	ft_lstclear_cmd(cmd);
	ft_lstclear(tokens);
	free(str);
	free(prompt);
}

int	ft_prompt(t_list **env_head, t_list **exp_head)
{
	t_cmd	*cmd;
	t_list	*tokens;
	char	*str;
	char	*prompt;

	cmd = NULL;
	tokens = NULL;
	str = NULL;
	prompt = NULL;
	while (1337)
	{
		str = ft_prompt_name();
		prompt = readline(str);
		if (!prompt)
			return (write(1, "exit\n", 5), ft_free_prompt(&cmd, &tokens, prompt,
					str), 0);
		add_history(prompt);
		ft_tokenizer(&tokens, prompt);
		if (tokens && ft_error_checker(tokens))
			cmd = ft_pase_token(&tokens, *env_head);
		if (cmd)
			ft_exec_cmd(cmd, env_head, exp_head);
		ft_free_prompt(&cmd, &tokens, prompt, str);
	}
}

static void	env_ignored(t_list **env, t_list **exp)
{
	char	*pwd;

	pwd = NULL;
	pwd = getcwd(NULL, 0);
	if (pwd)
	{
		ft_add_in_list(env, "PWD", pwd);
		ft_add_in_list(env, "_", "/usr/bin/env");
		ft_add_in_list(env, "PATH",
				"/usr/gnu/bin:/usr/local/bin:/bin:/usr/bin:.");
		ft_add_in_list(exp, "PWD", pwd);
		ft_add_in_list(exp, "_", "/usr/bin/env");
		ft_lstadd_back(exp, ft_lstnew(ft_strdup("OLDPWD"), NULL));
	}
	free(pwd);
}

int	main(int argc, char **argv, char **env)
{
	t_list	*env_head;
	t_list	*exp_head;
	char	*chek;

	chek = NULL;
	env_head = NULL;
	exp_head = NULL;
	(void)argv;
	chek = malloc(0);
	if (!chek)
		return (0);
	// atexit(ft_leaks);
	signal(SIGINT, sigint_handler);
	rl_catch_signals = 0;
	signal(SIGQUIT, SIG_IGN);
	if (argc == 1)
	{
		if (len_matrix(env) <= 1)
			env_ignored(&env_head, &exp_head);
		else
		{
			get_env(&env_head, env);
			get_env(&exp_head, env);
		}
		ft_shell_lvl(&env_head, &exp_head);
		ft_prompt(&env_head, &exp_head);
		ft_lstclear(&env_head);
		ft_lstclear(&exp_head);
	}
	free(chek);
	return (0);
}

// void	ft_leaks(void)
// {
// 	int		i;
// 	char	*p;
// 	char	*pe;

// 	i = getpid();
// 	p = ft_itoa(i);
// 	pe = ft_strjoin(ft_strdup("leaks "), p);
// 	system(pe);
// 	free(pe);
// 	free(p);
// }

// char	*ft_prompt_name(void)
// {
// 	char	*p;
// 	char	*cwd;
// 	char	*exit;

// 	exit = ft_itoa(g_exit_status);
// 	p = NULL;
// 	cwd = getcwd(0, 0);
// 	if (!cwd)
// 		cwd = ft_strdup("∅/");
// 	p = ft_strjoin(ft_strdup("\001\002 "), CYAN);
// 	p = ft_strjoin(p, cwd);
// 	if (!g_exit_status)
// 		p = ft_strjoin(p, GREEN);
// 	else
// 		p = ft_strjoin(p, RED);
// 	p = ft_strjoin(p, " | ");
// 	p = ft_strjoin(p, exit);
// 	p = ft_strjoin(p, " \001❯\002 ");
// 	p = ft_strjoin(p, WHITE);
// 	free(cwd);
// 	free(exit);
// 	return (p);
// }

// t_cmd	*ft_pase_token(t_list **tokens, t_list *env_head)
// {
// 	t_cmd	*cmd;

// 	cmd = NULL;
// 	// print_linked_list(*tokens, "BEFORE");
// 	ft_remove_var_q(tokens);
// 	ft_lexer_file(tokens, "<HERDOC>", "<DELIMITER>");
// 	ft_delimeter_expend(tokens);
// 	ft_trim_double_and_single(tokens);
// 	ft_join_delimiter(tokens);
// 	if (!ft_heredoc(tokens, env_head))
// 		return (NULL);
// 	ft_expend_var(tokens, env_head);
// 	ft_remove(tokens, "<VARIABLE>");
// 	ft_expend(tokens, env_head);
// 	ft_join_nodes(tokens);
// 	ft_lexer_file(tokens, "<OUT-REDIR>", "<FILE-OUT>");
// 	ft_lexer_file(tokens, "<APPEND>", "<FILE-A>");
// 	ft_lexer_file(tokens, "<IN-REDIR>", "<FILE-IN>");
// 	ft_remove(tokens, "<SPACE>");
// 	// print_linked_list(*tokens, "AFTER");
// 	cmd = ft_command_line(*tokens);
// 	ft_files(*tokens, &cmd);
// 	// print_linked_cmd(cmd, "last struct");
// 	return (cmd);
// }

// void	ft_free_prompt(t_cmd **cmd, t_list **tokens, char *prompt, char *str)
// {
// 	ft_lstclear_cmd(cmd);
// 	ft_lstclear(tokens);
// 	free(str);
// 	free(prompt);
// }

// int	ft_prompt(t_list **env_head, t_list **exp_head)
// {
// 	t_cmd	*cmd;
// 	t_list	*tokens;
// 	char	*str;
// 	char	*prompt;

// 	cmd = NULL;
// 	tokens = NULL;
// 	str = NULL;
// 	prompt = NULL;
// 	while (1337)
// 	{
// 		str = ft_prompt_name();
// 		prompt = readline(str);
// 		if (!prompt)
// 			return (ft_free_prompt(&cmd, &tokens, prompt, str), 0);
// 		add_history(prompt);
// 		ft_tokenizer(&tokens, prompt);
// 		if (tokens && ft_error_checker(tokens))
// 			cmd = ft_pase_token(&tokens, *env_head);
// 		if (cmd)
// 			ft_exec_cmd(cmd, env_head, exp_head);
// 		ft_free_prompt(&cmd, &tokens, prompt, str);
// 	}
// }

// static void	env_ignored(t_list **env, t_list **exp)
// {
// 	char	*pwd;

// 	pwd = NULL;
// 	pwd = getcwd(NULL, 0);
// 	if (pwd)
// 	{
// 		ft_add_in_list(env, "PWD", pwd);
// 		ft_add_in_list(env, "_", "/usr/bin/env");
// 		ft_add_in_list(env, "PATH",
// 				"/usr/gnu/bin:/usr/local/bin:/bin:/usr/bin:.");
// 		ft_add_in_list(exp, "PWD", pwd);
// 		ft_add_in_list(exp, "_", "/usr/bin/env");
// 		ft_lstadd_back(exp, ft_lstnew(ft_strdup("OLDPWD"), NULL));
// 	}
// 	free(pwd);
// }

// int	main(int argc, char **argv, char **env)
// {
// 	t_list	*env_head;
// 	t_list	*exp_head;
// 	char	*chek;

// 	chek = NULL;
// 	env_head = NULL;
// 	exp_head = NULL;
// 	(void)argv;
// 	chek = malloc(0);
// 	if (!chek)
// 		return (0);
// 	// atexit(ft_leaks);
// 	signal(SIGINT, sigint_handler);
// 	rl_catch_signals = 0;
// 	signal(SIGQUIT, SIG_IGN);
// 	if (argc == 1)
// 	{
// 		if (len_matrix(env) <= 1)
// 			env_ignored(&env_head, &exp_head);
// 		else
// 		{
// 			get_env(&env_head, env);
// 			get_env(&exp_head, env);
// 		}
// 		ft_shell_lvl(&env_head, &exp_head);
// 		ft_prompt(&env_head, &exp_head);
// 		ft_lstclear(&env_head);
// 		ft_lstclear(&exp_head);
// 	}
// 	free(chek);
// 	return (0);
// }
