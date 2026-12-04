#include <stdio.h>
#include <termios.h>

#include "../autocomplete/autocomplete.h"
#include "../handlers.h"
#include "../job/utils/utils.h"
#include "input.h"
#include "utils/utils.h"

void input(char **input_buffer) {
  struct termios current_termios_config;
  input_data input_data = {0};
  fflush(stdout);
  initialize_termios_config(&current_termios_config);

  reap_jobs(false);
  printf("$ ");

  static int relative_history_entry_idx = -1;
  while (true) {
    if (read_next_char(&input_data)) {
      switch ((int)input_data.current_char) {
      case ESCAPE_INTRODUCER: {
        read_next_char(&input_data);
        switch ((int)input_data.current_char) {
        case ARROW_INTRODUCER: {
          read_next_char(&input_data);
          switch ((int)input_data.current_char) {
          case UP:
          case DOWN: {
            handle_history_navigation(&input_data, &relative_history_entry_idx,
                                      (int)input_data.current_char == UP);
            break;
          }

          case RIGHT: {
            move_cursor_forwards(&input_data);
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
          jump_navigation(&input_data, (int)input_data.current_char);
          break;
        }
        }

        break;
      }

      case CMD_LEFT:
      case CMD_RIGHT: {
        jump_navigation(&input_data, (int)input_data.current_char);
        break;
      }

      case ENTER:
      case NEWLINE: {
        submit(&input_data, input_buffer, &relative_history_entry_idx);
        return;
      }

      case BACKSPACE: {

        delete_in_cursor_place(&input_data);
        break;
      }

      case TAB: {
        autocomplete(&input_data);
        break;
      }

      case CTRL_C: {
        exit_with_new_line();
        return;
      }

      default: {
        write_in_cursor_place(&input_data);
        break;
      }
      }

      reprint_output_line(&input_data);
      continue;
    }
  }
}
