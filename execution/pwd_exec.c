#include "../minishell.h"

void pwd_exec()
{
    char *buffer;
    size_t size;

    buffer = NULL;
    size = 0;
    getcwd(buffer, size);
    printf("%s", buffer);
    free(buffer);
}