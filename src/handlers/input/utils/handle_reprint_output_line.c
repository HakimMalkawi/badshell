#include <stdio.h>
#include <string.h>
#include <unistd.h>

#include "utils.h"

#define INPUT_START_POSITION 3

void handle_reprint_output_line(const input_data *input_data) {
  char ansi_clearline[8];
  sprintf(ansi_clearline, "\x1b[%dG\x1b[K", INPUT_START_POSITION);

  char ansi_place_cursor[4 + sizeof(input_data->cursor_position +
                                    INPUT_START_POSITION)];
  sprintf(ansi_place_cursor, "\x1b[%dG",
          input_data->cursor_position + INPUT_START_POSITION);

  const char command_start[] = "$ ";

  const size_t output_size = input_data->length + strlen(command_start) +
                             strlen(ansi_clearline) +
                             strlen(ansi_place_cursor) + 1;
  char output_buffer[output_size];
  sprintf(output_buffer, "%s%s%s%s", command_start, ansi_clearline,
          input_data->buffer, ansi_place_cursor);

  write(STDOUT_FILENO, output_buffer, output_size);
}

#undef INPUT_START_POSITION