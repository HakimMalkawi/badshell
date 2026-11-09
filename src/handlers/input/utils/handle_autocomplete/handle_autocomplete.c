#include <dirent.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "../../../../utils/utils.h"
#include "../../input.h"
#include "../utils.h"
#include "handle_autocomplete.h"
#include "handle_find_matches/handle_find_matches.h"
#include "handle_find_matches/utils/utils.h"
#include "utils/utils.h"

void handle_autocomplete(input_data *input_data) {
  if (!input_data->length) {
    return;
  }

  static char *prev_input = NULL;
  static bool is_first_tab_attempt = true;

  arg_matches_data arg_matches = {
      .names = malloc(10 * sizeof(char *)),
      .capacity = 10,
      .count = 0,
  };

  str_data latest_arg = {
      .name = "",
      .length = 0,
  };

  if (get_has_input_changed(input_data->buffer, &prev_input)) {
    is_first_tab_attempt = true;
  }

  const int original_cursor_position = input_data->cursor_position;
  input_data->cursor_position = input_data->length;
  handle_jump_navigation(input_data, OPT_LEFT);
  int input_arg_start_index =
      !input_data->cursor_position ? 0 : input_data->cursor_position + 1;
  input_data->cursor_position = original_cursor_position;

  latest_arg.name = strdup(input_data->buffer + input_arg_start_index);
  latest_arg.length = strlen(latest_arg.name);

  if (!input_arg_start_index) {
    handle_find_exec_arg_matches(&arg_matches, &latest_arg);
  }
  if (!arg_matches.count) {
    handle_find_file_arg_matches(&arg_matches, &latest_arg,
                                 &input_arg_start_index);
  }

  switch (arg_matches.count) {
  case 0: {
    printf("\x07");
    break;
  }

  case 1: {
    handle_append_autocompleted_arg(input_data, input_arg_start_index,
                                    arg_matches.names[0], true);
    break;
  }

  default: {
    if (is_first_tab_attempt) {
      printf("\x07");

      str_data autocompleted_arg =
          handle_find_longest_common_prefix(&latest_arg, &arg_matches);

      if (autocompleted_arg.length > latest_arg.length &&
          strcmp(latest_arg.name, autocompleted_arg.name)) {
        handle_append_autocompleted_arg(input_data, input_arg_start_index,
                                        autocompleted_arg.name, false);
      }
      free(autocompleted_arg.name);
    }

    else {
      printf("\n");
      for (int match_idx = 0; match_idx < arg_matches.count; match_idx++) {
        printf("%s  ",
               enforce_filepath_formatting(arg_matches.names[match_idx]));
      }
      printf("\n");
    }
    break;
  }
  }

  prev_input = strdup(input_data->buffer);
  is_first_tab_attempt = false;
  free(latest_arg.name);
  latest_arg.name = NULL;
  handle_free_matches(&arg_matches);
}