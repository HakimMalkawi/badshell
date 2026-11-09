#include "utils.h"

void move_cursor_backwards(input_data *input_data) {
  if (input_data->cursor_position > 0) {
    input_data->cursor_position--;
  }
}