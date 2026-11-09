#include <string.h>
#include <unistd.h>

#include "utils.h"

void handle_submit(const input_data *input_data, char **input_buffer) {
  *input_buffer = strdup(input_data->length ? input_data->buffer : "");
  write(STDOUT_FILENO, "\n", 1);
}