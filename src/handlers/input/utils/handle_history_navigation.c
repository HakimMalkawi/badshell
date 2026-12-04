#include <stdio.h>
#include <string.h>
#include <termios.h>

#include "../../handlers.h"
#include "../input.h"

void handle_history_navigation(input_data *input_data,
                               int *relative_history_entry_idx,
                               bool is_next_entry) {
  args *history_entries = read_history();

  if (!history_entries->length) {
    free_args(history_entries);
    return;
  }

  if (is_next_entry) {
    *relative_history_entry_idx =
        *relative_history_entry_idx == history_entries->length - 1
            ? 0
            : *relative_history_entry_idx + 1;
  } else {
    *relative_history_entry_idx = *relative_history_entry_idx > 0
                                      ? *relative_history_entry_idx - 1
                                      : history_entries->length - 1;
  }

  char *current_history_entry =
      history_entries
          ->values[history_entries->length - 1 - *relative_history_entry_idx];
  snprintf(input_data->buffer, strlen(current_history_entry), "%s",
           current_history_entry);
  input_data->length = strlen(input_data->buffer);
  input_data->cursor_position = input_data->length;

  free_args(history_entries);
}