#pragma once

#include "../handlers/find_matches/find_matches.h"
#include <stddef.h>

typedef struct {
  size_t length;
  char **values;
} args;

typedef struct {
  const char *input;
  const int input_len;
  int *input_idx;
  char **arg;
  int *arg_index;
} tokenizer_args;

str_data arr_to_str(args array, char *delimiter);
args build_args(const char *user_input);
void free_args(const args *input_args);
str_data int_to_str(int number);
char *resolve_path(const char *path);
void tokenizer(const tokenizer_args args, const char separator,
               const char *esc_chars);
[[noreturn]] void exit_with_error(const char *error_message);
[[noreturn]] void exit_with_new_line(void);