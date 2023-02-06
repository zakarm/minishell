#include "../minishell.h"

//bool == 1 with \n else not
void echo_exec(char *s, int bool)
{
    if (s)
    {
        if (!bool)
            printf("%s", s);
        else
            printf("%s\n", s);
    }
    else if (!bool)
        return ;
    else
        printf("\n");
}