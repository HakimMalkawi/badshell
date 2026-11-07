#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include "utils.h"

[[noreturn]] void exit_with_error(const char *error_message)
{
    if (error_message)
    {
        printf("Error: %s!\n", error_message);
    }
    _Exit(1);
}

[[noreturn]] void exit_with_new_line(void)
{

    printf("\n");
    _Exit(0);
}

bool handle_backslash(tokenizer_args args, char *esc_chars)
{
    bool is_next_char_escapable = false;
    while (true)
    {
        if (esc_chars == NULL)
        {
            is_next_char_escapable = true;
            break;
        }

        for (int esc_char_idx = -1; esc_chars[++esc_char_idx];)
        {
            if (args.input[(*args.input_idx) + 1] == esc_chars[esc_char_idx])
            {
                is_next_char_escapable = true;
                break;
            }
        }

        break;
    }

    if (is_next_char_escapable)
    {
        (*args.arg)[(*args.arg_index)++] = args.input[++(*args.input_idx)];
        (*args.input_idx)++;
        return is_next_char_escapable;
    }

    (*args.arg)[(*args.arg_index)++] = args.input[(*args.input_idx)++];
    return is_next_char_escapable;
}

char *resolve_path(char *path)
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

void tokenizer(tokenizer_args args, const char separator, char *esc_chars)
{
    ++(*args.input_idx);

    while (args.input[*args.input_idx] != separator && *args.input_idx < args.input_len)
    {
        if (args.input[*args.input_idx] == '\\' && esc_chars != NULL)
        {
            handle_backslash(args, esc_chars);
            continue;
        }

        (*args.arg)[(*args.arg_index)++] = args.input[(*args.input_idx)++];
    }

    if (args.input[*args.input_idx] != separator)
    {
        exit_with_error("No closing qoute found");
    }

    ++(*args.input_idx);
}

args build_args(const char *user_input)
{
    const size_t user_input_len = strlen(user_input);

    args args = {
        .length = 0,
        .values = malloc(user_input_len * sizeof(char *)),
    };

    for (int user_input_index = 0; user_input_index < user_input_len;)
    {
        while (user_input[user_input_index] == ' ')
        {
            ++user_input_index;
        };

        char *arg = malloc(user_input_len * sizeof(char));
        int arg_index = 0;
        while (user_input_index < user_input_len && user_input[user_input_index] != ' ')
        {
#define SINGLE_QOUTE_CHAR '\''
#define DOUBLE_QOUTE_CHAR '\"'
#define BACKSLASH_CHAR '\\'
#define DOUBLE_QOUTE_ESC_CHARS "\"\\$`"

            tokenizer_args tokenizer_args = {
                .input = user_input,
                .input_len = user_input_len,
                .input_idx = &user_input_index,
                .arg = &arg,
                .arg_index = &arg_index,
            };

            switch (user_input[user_input_index])
            {
            case SINGLE_QOUTE_CHAR:
            {
                tokenizer(tokenizer_args, SINGLE_QOUTE_CHAR, NULL);
                continue;
            }
            case DOUBLE_QOUTE_CHAR:
            {
                tokenizer(tokenizer_args, DOUBLE_QOUTE_CHAR, DOUBLE_QOUTE_ESC_CHARS);
                continue;
            }
            case BACKSLASH_CHAR:
            {
                handle_backslash(tokenizer_args, NULL);
                continue;
            }
            }

            arg[arg_index++] = user_input[user_input_index++];

#undef SINGLE_QOUTE_CHAR
#undef DOUBLE_QOUTE_CHAR
#undef BACKSLASH_CHAR
#undef DOUBLE_QOUTE_ESC_CHARS
        }

        if (!(arg = realloc(arg, (arg_index + 1) * sizeof(char))))
        {
            exit_with_error("Failed shrink reallocation on arg string");
        }

        arg[arg_index] = '\0';
        if (strlen(arg))
        {
            args.values[args.length++] = arg;
            continue;
        }
        free(arg);
    }

    if (!(args.values = realloc(args.values, (args.length + 1) * sizeof(char *))))
    {
        exit_with_error("Failed shrink reallocation on args array");
    }
    args.values[args.length] = NULL;
    return args;
}