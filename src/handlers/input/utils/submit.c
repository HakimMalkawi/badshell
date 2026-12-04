#include <string.h>
#include <unistd.h>

#include "utils.h"

void submit(const input_data *input_data, char **input_buffer,
            int *relative_history_entry_idx) {
  *relative_history_entry_idx = -1;
  *input_buffer = strdup(input_data->length ? input_data->buffer : "");
  write(STDOUT_FILENO, "\n", 1);
}