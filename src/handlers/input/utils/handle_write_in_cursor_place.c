#include "utils.h"

void handle_write_in_cursor_place(input_data *input_data) {
  for (int index = input_data->length; index > input_data->cursor_position;
       index--) {
    input_data->buffer[index] = input_data->buffer[index - 1];
  }

  input_data->buffer[input_data->cursor_position] = input_data->current_char;
  input_data->cursor_position++;
  input_data->buffer[++input_data->length] = '\0';
}
