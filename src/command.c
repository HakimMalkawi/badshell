#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include <unistd.h>
#include <errno.h>
#include <sys/stat.h>
#include <sys/wait.h>

#include "command.h"
#include "utils.h"

#ifdef _WIN32
#define FILE_SEPARATOR ";"
#else
#define FILE_SEPARATOR ":"
#endif

#define GEN_COMMAND_DATA(NAME)       \
    [NAME##_command] = {             \
        .literal = #NAME,            \
        .name = NAME##_command,      \
        .length = sizeof(#NAME) - 1, \
    },

static const internal_cmd INTERNAL_COMMAND_TABLE[internal_command_count] = {
    FOR_COMMAND(GEN_COMMAND_DATA)};

static cmd_name get_internal_command_enum_val(const char *command_name)
{
#define GEN_COMPARISONS(NAME)                   \
    if (!strcmp(#NAME, command_name))           \
    {                                           \
        return GEN_INTERNAL_COMMAND_NAME(NAME); \
    }

    FOR_COMMAND(GEN_COMPARISONS)
    exit_with_error("Internal name is out of sync");
}

cmd generate_command(const char *command_name, const origin_name origin, char *path)
{
#define BASE_COMMAND_PROPS(CAST, ...)   \
    (CAST){                             \
        .literal = command_name,        \
        .length = strlen(command_name), \
        __VA_ARGS__}

    cmd command = {.origin = origin};

    switch (command.origin)
    {
    case internal_origin:
    {
        command.internal_command = &(INTERNAL_COMMAND_TABLE[get_internal_command_enum_val(command_name)]);
        break;
    }

    case external_origin:
    {
        command.external_command = BASE_COMMAND_PROPS(external_cmd, .path = path);
        break;
    }

    case unknown_origin:
    {
        command.unknown_command = BASE_COMMAND_PROPS(unknown_cmd);
        break;
    }
    }

    return command;
}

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

void handle_unknown_command(const char *command_name)
{
    printf("%s: not found\n", command_name ? command_name : "' '");
}

void handle_external_command(const cmd command, char *const *input_arg_values)
{
    const pid_t pid = fork();

    switch (pid)
    {
    case -1:
    {
        exit_with_error("Error spawning child process");
        break;
    };

    case 0:
    {
        execv(command.external_command.path, input_arg_values);
        break;
    }

    default:
    {
        int status;

        if (waitpid(pid, &status, 0) == -1)
        {
            exit_with_error("Error when terminating child proceess");
        }

        else if (WIFEXITED(status))
        {
            break;
        }

        exit_with_error("Child process exited in an unexpected way");
    }
    }

    free(command.external_command.path);
}

void handle_echo_command(char *const *input_arg_values)
{
    size_t alloc_size = sizeof(char);
    char *output_str = calloc(alloc_size, alloc_size);

    for (int input_arg_index = 1; input_arg_values[input_arg_index];)
    {
        const size_t curr_input_arg_len = strlen(input_arg_values[input_arg_index]);
        const size_t prev_output_str_len = (alloc_size / sizeof(char) - 1);
        const size_t SEPARATOR_CHAR_AND_NULL_TERMINATOR = 2;

        alloc_size += (curr_input_arg_len + 1) * sizeof(char);
        if (!(output_str = realloc(output_str, alloc_size)))
        {
            exit_with_error("Failed to expand output string allocation");
        }

        snprintf(output_str + prev_output_str_len, curr_input_arg_len + SEPARATOR_CHAR_AND_NULL_TERMINATOR, "%s ", input_arg_values[input_arg_index++]);
    }

    printf("%s\n", output_str);
    free(output_str);
}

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

void handle_type_command(const args input_args)
{
    for (int input_arg_index = 1; input_arg_index < input_args.length; ++input_arg_index)
    {
        const char *input_arg = input_args.values[input_arg_index];
        const cmd command = find_command(input_arg);

        switch (command.origin)
        {
        case internal_origin:
            printf("%s is a shell builtin\n", command.internal_command->literal);
            break;

        case external_origin:
            printf("%s is %s\n", command.external_command.literal, command.external_command.path);
            free(command.external_command.path);
            break;

        case unknown_origin:
            handle_unknown_command(input_arg);
            break;
        }
    }
}

#undef GEN_COMMAND_DATA
#undef GEN_COMPARISONS
#undef FILE_SEPARATOR
#undef BASE_COMMAND_PROPS