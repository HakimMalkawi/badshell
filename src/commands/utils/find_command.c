#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include <unistd.h>
#include <sys/stat.h>
#include <sys/wait.h>

#include "utils.h"
#include "../../utils/utils.h"

#ifdef _WIN32
#define FILE_SEPARATOR ";"
#else
#define FILE_SEPARATOR ":"
#endif

cmd find_command(const char *command_name)
{
    for (int index = 0; index < internal_command_count; ++index)
    {
        if (!strcmp(INTERNAL_COMMAND_TABLE[index].literal, command_name))
        {
            return generate_command(command_name, internal_origin, NULL);
        }
    }

    const char *raw_path = getenv("PATH");
    if (!raw_path)
    {
        exit_with_error("Path enviroment not found");
    }

    char *const path_cpy = strdup(raw_path);
    if (!path_cpy)
    {
        exit_with_error("String duplication failed");
    }
    char *path_remainder;
    char *path_token = strtok_r(path_cpy, FILE_SEPARATOR, &path_remainder);
    cmd command = generate_command(command_name, unknown_origin, NULL);
    while (path_token)
    {
        const size_t SEPARATOR_CHAR_AND_NULL_TERMINATOR = 2;
        const size_t path_len = strlen(path_token) + strlen(command_name) + SEPARATOR_CHAR_AND_NULL_TERMINATOR;

        char *const path = malloc(path_len);
        if (!path)
        {
            exit_with_error("Memory allocation failed");
        }

        if (snprintf(path, path_len, "%s/%s", path_token, command_name) != (path_len - 1))
        {
            exit_with_error("String manipulation failed");
        }

        struct stat file_metadata;
        if ((!stat(path, &file_metadata)) && S_ISREG(file_metadata.st_mode) && (!access(path, X_OK)))
        {
            command = generate_command(command_name, external_origin, path);
            break;
        }

        path_token = strtok_r(NULL, FILE_SEPARATOR, &path_remainder);
        free(path);
    }

    free(path_cpy);
    return command;
}

#undef FILE_SEPARATOR
