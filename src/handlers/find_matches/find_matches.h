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

void find_exec_arg_matches(const str_data *last_input_arg,
                           arg_matches_data *arg_matches);
void find_file_arg_matches(const str_data *last_input_arg,
                           arg_matches_data *arg_matches);
