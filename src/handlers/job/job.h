#pragma once

#include <stdbool.h>

#include "../../utils/utils.h"

typedef struct {
  args numbers;
  args entries;
} jobs_data;

void job(args input_args, void (*run)(args input_args, bool is_forked));
