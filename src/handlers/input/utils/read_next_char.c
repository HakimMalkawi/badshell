#include <unistd.h>

#include "utils.h"

size_t read_next_char(input_data *input_data) {
  return read(STDIN_FILENO, &(input_data->current_char), 1);
}