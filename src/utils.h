#pragma once

typedef struct TokenizedArguments
{
    size_t length;
    char **values;
} args;

typedef struct TokenizerArguments
{
    const char *input;
    const int input_len;
    int *input_idx;
    char **arg;
    int *arg_index;
} tokenizer_args;

args build_args(const char *user_input);

char *resolve_path(char *path);

[[noreturn]] void exit_with_error(const char *error_message);

[[noreturn]] void exit_with_new_line(void);