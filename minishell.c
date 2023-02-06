#include "minishell.h"

int    main()
{
    int      i;
    char    *prompt;
    char    *cwd;
    char    *dir;

    i = 0;
    while (42)
    {
        cwd = getcwd(0, 0);
        if (!cwd)
            cwd = ft_strdup("Minishell");
        dir = ft_strdup("\033[0;37m╭─\033[0;33m ~");
        dir = ft_strjoin(dir,cwd);
        dir = ft_strjoin(dir, "\033[0;37m\n╰─❯ ");
        prompt = readline(dir);
        add_history(prompt);
        pwd_exec();
        free(dir);
    }
}