#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/wait.h>
#include <unistd.h>

#include "../input/input.h"
#include "autocomplete.h"
#include "../find_matches/find_matches.h"
#include "../find_matches/utils/utils.h"
#include "utils/utils.h"

void autocomplete(input_data *input_data) {
  static char *prev_input = NULL;
  static bool is_first_tab_attempt = true;

  arg_matches_data arg_matches = {0};
  find_completions(input_data->buffer, &arg_matches);

  is_first_tab_attempt = get_has_input_changed(input_data->buffer, &prev_input)
                             ? true
                             : is_first_tab_attempt;

  int last_input_arg_index = get_last_input_arg_index(input_data);
  str_data last_input_arg = {
      .name = strdup(input_data->buffer + last_input_arg_index),
      .length = strlen(last_input_arg.name),
  };

  if (!last_input_arg_index) {
    find_exec_arg_matches(&last_input_arg, &arg_matches);
  }
  if (!arg_matches.count) {
    find_file_arg_matches(&last_input_arg, &arg_matches);
  }

  for (int match_idx = 0; match_idx < arg_matches.count; match_idx++) {
    enforce_filepath_formatting(arg_matches.names[match_idx]);
  }

  switch (arg_matches.count) {
  case 0: {
    printf("\x07");
    break;
  }

  case 1: {
    int index_offset = last_input_arg.name[last_input_arg.length - 1] == ' '
                           ? strlen(input_data->buffer)
                           : 0;
    append_autocompleted_arg(input_data, last_input_arg_index + index_offset,
                             arg_matches.names[0], true);

    break;
  }

  default: {
    if (is_first_tab_attempt) {
      printf("\x07");

      str_data autocompleted_arg =
          find_longest_common_prefix(&last_input_arg, &arg_matches);

      if (autocompleted_arg.length > last_input_arg.length &&
          strcmp(last_input_arg.name, autocompleted_arg.name)) {
        append_autocompleted_arg(input_data, last_input_arg_index,
                                 autocompleted_arg.name, false);
      }
      free(autocompleted_arg.name);
    }

    else {
      printf("\n");
      for (int match_idx = 0; match_idx < arg_matches.count; match_idx++) {
        printf("%s  ", arg_matches.names[match_idx]);
      }
      printf("\n");
    }
    break;
  }
  }

  prev_input = strdup(input_data->buffer);
  is_first_tab_attempt = false;
  free(last_input_arg.name);
  free_matches(&arg_matches);
}