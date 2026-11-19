#pragma once

#include "../../../input/input.h"
#include "find_matches/find_matches.h"

typedef struct {
  char **names;
  size_t count;
} internal_commands_data;

void autocomplete(input_data *input_data);
void find_completions(const char *input_arg, arg_matches_data *input_args);
FILE *open_completions_file(char *mode_flag);