/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zmrabet <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/02/06 09:44:39 by ael-mouz          #+#    #+#             */
/*   Updated: 2023/03/09 19:47:46 by zmrabet          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

static t_cmd	*ft_pase_token(t_list **tokens, t_list *env_head)
{
	t_cmd	*cmd;

	cmd = NULL;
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
	cmd = ft_command_line(*tokens);
	ft_files(*tokens, &cmd);
	return (cmd);
}

static void	ft_free_prompt(t_cmd **cmd, t_list **tokens, char *prompt)
{
	ft_lstclear_cmd(cmd);
	ft_lstclear(tokens);
	free(prompt);
}

static int	ft_prompt(t_list **env_head, t_list **exp_head)
{
	t_cmd	*cmd;
	t_list	*tokens;
	char	*prompt;

	cmd = NULL;
	tokens = NULL;
	prompt = NULL;
	while (1337)
	{
		prompt = readline("MINISHEL ❯ ");
		if (!prompt)
			return (write(1, "exit\n", 5), ft_free_prompt(&cmd, &tokens,
					prompt), 0);
		add_history(prompt);
		ft_tokenizer(&tokens, prompt);
		if (tokens && ft_error_checker(tokens))
			cmd = ft_pase_token(&tokens, *env_head);
		if (cmd)
			ft_exec_cmd(cmd, env_head, exp_head);
		ft_free_prompt(&cmd, &tokens, prompt);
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
	char	*check;

	check = NULL;
	env_head = NULL;
	exp_head = NULL;
	(void)argv;
	check = malloc(0);
	if (!check)
		return (0);
	signals_();
	if (argc > 1)
		return (1);
	if (len_matrix(env) <= 1)
		env_ignored(&env_head, &exp_head);
	else
	{
		get_env(&env_head, env);
		get_env(&exp_head, env);
	}
	ft_shell_lvl(&env_head, &exp_head);
	ft_prompt(&env_head, &exp_head);
	return (ft_lstclear(&env_head), ft_lstclear(&exp_head), rl_clear_history(),
		free(check), 0);
}
