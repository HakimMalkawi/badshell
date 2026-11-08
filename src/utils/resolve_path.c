#include <stdlib.h>
#include <stdio.h>
#include <string.h>

#include "utils.h"

char *resolve_path(const char *path)
{
    const char *env_path = getenv("HOME");
    if (!env_path)
    {
        exit_with_error("Path enviroment not found");
    }

    const size_t input_path_len = strlen(path ? path : "");
    const size_t resolved_path_max_len = strlen(env_path) + input_path_len + 1;
    char *const resolved_path = malloc(resolved_path_max_len * sizeof(char));

    if (input_path_len)
    {
        char *const path_start = strndup(path, 1);
        switch (strcmp(path_start, "~"))
        {
        case 0:
        {
            snprintf(resolved_path, resolved_path_max_len, "%s%s", env_path, path + 1);
            break;
        }

        default:
        {
            strcpy(resolved_path, path);
            break;
        }
        }

        free(path_start);
    }
    else
    {
        strcpy(resolved_path, env_path);
    }

    return resolved_path;
}
