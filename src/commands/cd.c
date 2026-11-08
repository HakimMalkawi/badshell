#include <stdlib.h>
#include <stdio.h>
#include <unistd.h>
#include <errno.h>

#include "commands.h"
#include "../utils/utils.h"

void handle_cd_command(const args input_args)
{
    if (input_args.length > 2)
    {
        printf("cd: too many arguments\n");
        return;
    }

    const char *path = input_args.values[1];

    char *resolved_path = resolve_path(path);
    switch (chdir(resolved_path))
    {
    case -1:
    {
        switch (errno)
        {
        case ENOENT:
        {
            printf("cd: %s: No such file or directory\n", resolved_path);
            break;
        }

        case EACCES:
        {
            printf("cd: %s: You do not have the necessary permissions to acces this directory\n", resolved_path);
            break;
        }

        default:
        {
            exit_with_error("This specific cd error has not been handled\n");
            break;
        }
        }
        break;
    }

    case 0:
    default:
    {
        break;
    }
    }

    free(resolved_path);
}