#pragma once

#include "../../../input/input.h"

typedef struct {
  char **names;
  size_t count;
} internal_commands_data;

void autocomplete(input_data *input_data);