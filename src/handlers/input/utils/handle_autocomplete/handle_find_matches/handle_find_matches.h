#pragma once

#include <dirent.h>
#include <stddef.h>

typedef struct {
  char **names;
  size_t capacity;
  size_t count;
} arg_matches_data;

typedef struct {
  char *name;
  size_t length;
} str_data;

void handle_find_exec_arg_matches(arg_matches_data *arg_matches,
                                  const str_data *latest_arg);
void handle_find_file_arg_matches(arg_matches_data *arg_matches,
                                  const str_data *latest_arg,
                                  int *input_arg_start_index);
