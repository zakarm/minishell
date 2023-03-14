/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ael-mouz <ael-mouz@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/02/06 09:44:39 by ael-mouz          #+#    #+#             */
/*   Updated: 2023/03/14 17:17:59 by ael-mouz         ###   ########.fr       */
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

char	*ft_generat_prompt(void)
{
	t_main	m;

	m.prompt = ft_strdup(WHITE "  " YELLOW);
	getcwd(m.cwd, sizeof(m.cwd));
	m.t = time(NULL);
	m.tm = localtime(&m.t);
	strftime(m.time_str, sizeof(m.time_str), "%I:%M:%S %p", m.tm);
	m.dir = basename(m.cwd);
	m.prompt = ft_strjoin(m.prompt, m.dir);
	if (system("git rev-parse --is-inside-work-tree > /dev/null 2>&1") == 0)
	{
		m.fp = popen("git rev-parse --abbrev-ref HEAD 2>/dev/null", "r");
		fgets(m.buf, 1024, m.fp);
		pclose(m.fp);
		m.buf[strcspn(m.buf, "\n")] = 0;
		m.prompt = ft_strjoin(m.prompt, WHITE " on   " GREEN);
		m.prompt = ft_strjoin(m.prompt, m.buf);
	}
	m.prompt = ft_strjoin(m.prompt, WHITE " at  " CYAN);
	m.prompt = ft_strjoin(m.prompt, m.time_str);
	if (!g_exit_status)
		m.prompt = ft_strjoin(m.prompt, GREEN " ✔ ❯ " WHITE);
	else
		m.prompt = ft_strjoin(m.prompt, RED " ✗ ❯ " WHITE);
	return (m.prompt);
}

static int	ft_prompt(t_list **env_head, t_list **exp_head)
{
	t_cmd	*cmd;
	t_list	*tokens;
	char	*prompt;
	char	*str;

	cmd = NULL;
	tokens = NULL;
	prompt = NULL;
	str = NULL;
	while (1337)
	{
		str = ft_generat_prompt();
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
