#include "../../input/input.h"
#include "../../input/utils/utils.h"

int get_last_input_arg_index(input_data *input_data) {
  const int original_cursor_position = input_data->cursor_position;
  input_data->cursor_position = input_data->length;
  jump_navigation(input_data, OPT_LEFT);
  int last_input_arg_index =
      !input_data->cursor_position ? 0 : input_data->cursor_position + 1;
  input_data->cursor_position = original_cursor_position;

  return last_input_arg_index;
}
