#include "./utils.h"

#define GUARD_OUT_OF_BOUNDS(OP)                                                \
  int next_cursor_position = input_data->cursor_position;                      \
  next_cursor_position OP;                                                     \
  if (next_cursor_position < 0 || next_cursor_position > input_data->length) { \
    break;                                                                     \
  }

#define JUMP_TO_NEXT_WORD(OP)                                                  \
  if (input_data->buffer[input_data->cursor_position] == ' ' ||                \
      input_data->buffer[input_data->cursor_position] == '\0') {               \
    while (input_data->buffer[input_data->cursor_position] == ' ' ||           \
           input_data->buffer[input_data->cursor_position] == '\0') {          \
      GUARD_OUT_OF_BOUNDS(OP)                                                  \
      input_data->cursor_position OP;                                          \
    }                                                                          \
  }                                                                            \
                                                                               \
  while (input_data->buffer[input_data->cursor_position] != ' ') {             \
    GUARD_OUT_OF_BOUNDS(OP)                                                    \
    input_data->cursor_position OP;                                            \
  }

void jump_navigation(input_data *input_data,
                     jump_navigation_codes jump_navigation_codes) {

  switch (jump_navigation_codes) {
  case CMD_LEFT: {
    input_data->cursor_position = 0;
    break;
  }

  case CMD_RIGHT: {
    input_data->cursor_position = input_data->length;
    break;
  }

  case OPT_LEFT: {
    JUMP_TO_NEXT_WORD(--)
    break;
  }

  case OPT_RIGHT: {
    JUMP_TO_NEXT_WORD(++)
    break;
  }

  default:
    break;
  }
}

#undef GUARD_OUT_OF_BOUNDS
#undef JUMP_TO_NEXT_WORD