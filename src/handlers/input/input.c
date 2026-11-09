#include <stdio.h>
#include <termios.h>

#include "../handlers.h"
#include "input.h"
#include "utils/handle_autocomplete/handle_autocomplete.h"
#include "utils/utils.h"

void handle_input(char **input_buffer) {
  struct termios current_termios_config;
  input_data input_data;
  input_data.buffer[0] = '\0';
  input_data.length = 0;
  input_data.current_char = '\0';
  input_data.cursor_position = 0;
  fflush(stdin);
  fflush(stdout);
  setvbuf(stdin, NULL, _IONBF, BUFSIZ);
  setvbuf(stdout, NULL, _IONBF, BUFSIZ);
  initialize_termios_config(&current_termios_config);

  printf("$ ");

  while (true) {
    if (read_next_char(&input_data)) {
      switch ((int)input_data.current_char) {
      case ESCAPE_INTRODUCER: {
        read_next_char(&input_data);
        switch ((int)input_data.current_char) {
        case ARROW_INTRODUCER: {
          read_next_char(&input_data);
          switch ((int)input_data.current_char) {
          case UP: {
            break;
          }

          case RIGHT: {
            move_cursor_forwards(&input_data);
            break;
          }

          case DOWN: {
            break;
          }

          case LEFT: {
            move_cursor_backwards(&input_data);
            break;
          }
          }
          break;
        }

        case OPT_LEFT:
        case OPT_RIGHT:

        {
          handle_jump_navigation(&input_data, (int)input_data.current_char);
          break;
        }
        }

        break;
      }

      case CMD_LEFT:
      case CMD_RIGHT: {
        handle_jump_navigation(&input_data, (int)input_data.current_char);
        break;
      }

      case ENTER:
      case NEWLINE: {
        handle_submit(&input_data, input_buffer);
        return;
      }

      case BACKSPACE: {

        handle_delete_in_cursor_place(&input_data);
        break;
      }

      case TAB: {
        handle_autocomplete(&input_data);
        break;
      }

      case CTRL_C: {
        exit_with_new_line();
        return;
      }

      default: {
        handle_write_in_cursor_place(&input_data);
        break;
      }
      }

      handle_reprint_output_line(&input_data);
      continue;
    }
  }
}
