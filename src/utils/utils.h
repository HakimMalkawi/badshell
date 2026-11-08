#pragma once

#include <stdlib.h>
#include <stdio.h>
#include <string.h>

typedef struct
{
    size_t length;
    char **values;
} args;

typedef struct
{
    const char *input;
    const int input_len;
    int *input_idx;
    char **arg;
    int *arg_index;
} tokenizer_args;

args build_args(const char *user_input);

char *resolve_path(const char *path);

void tokenizer(tokenizer_args args, const char separator, char *esc_chars);

[[noreturn]] void exit_with_error(const char *error_message);

[[noreturn]] void exit_with_new_line(void);