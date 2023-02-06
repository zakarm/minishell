#include "../minishell.h"

void pwd_exec()
{
    char *buffer;
    buffer = getcwd(NULL, 0);
    if (!buffer)
    {
        printf("Permission denied");
        return ;
    }
    printf("%s\n", buffer);
    free(buffer);
}