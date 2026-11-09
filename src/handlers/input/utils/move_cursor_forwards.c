#include "utils.h"

void move_cursor_forwards(input_data *input_data) {
  if (input_data->cursor_position < input_data->length) {
    input_data->cursor_position++;
  }
}