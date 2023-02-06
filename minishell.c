#include "minishell.h"

int    main()
{
    int      i;
    char    *prompt;
    char    *buf;
    size_t   size;
    char    *cwd;
    char    *dir;

    i = 0;
    while (42)
    {
        buf = NULL;
        size = 0;
        cwd = getcwd(buf, size);
        dir = ft_strdup("\033[0;37m╭─\033[0;33m ~");
        dir = ft_strjoin(dir,cwd);
        dir = ft_strjoin(dir, "\033[0;37m\n╰─❯ ");
        prompt = readline(dir);
        add_history(prompt);
        //echo_exec(NULL, 1);
        //ft(p);
        free(dir);
        // system("leaks minishell");
    }
}