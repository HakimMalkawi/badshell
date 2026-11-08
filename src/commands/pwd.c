#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include <unistd.h>
#include <errno.h>
#include <sys/wait.h>

#include "commands.h"
#include "../utils/utils.h"

char *handle_pwd_command(const bool should_return_path)
{
    size_t dir_path_size = 250 * sizeof(char);
    char *current_path = malloc(dir_path_size);

    while (!getcwd(current_path, dir_path_size) && ERANGE == errno)
    {
        dir_path_size = dir_path_size * 2;
        if (!(current_path = realloc(current_path, dir_path_size)))
        {
            exit_with_error("Could not reallocate properly");
        }
    }

    if (should_return_path)
    {
        return current_path;
    }

    printf("%s\n", current_path);
    free(current_path);
    return NULL;
}
