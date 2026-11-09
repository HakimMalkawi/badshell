#pragma once

#include <stddef.h>

#include "../../../input/input.h"

typedef struct {
  char **names;
  size_t count;
} internal_commands_data;

void handle_autocomplete(input_data *input_data);