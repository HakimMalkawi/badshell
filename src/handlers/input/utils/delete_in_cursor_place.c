#include "utils.h"

void delete_in_cursor_place(input_data *input_data) {
  if (input_data->length && input_data->cursor_position) {
    for (int index = input_data->cursor_position - 1;
         index < input_data->length; index++) {
      input_data->buffer[index] = input_data->buffer[index + 1];
    }

    input_data->length--;
    move_cursor_backwards(input_data);
  }
  input_data->buffer[input_data->length] = '\0';
}