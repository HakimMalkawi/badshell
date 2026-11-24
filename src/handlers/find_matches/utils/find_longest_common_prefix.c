#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "../find_matches.h"
#include "utils.h"

str_data find_longest_common_prefix(const str_data *last_input_arg,
                                    const arg_matches_data *arg_matches) {

  int trimmed_path_end_index = last_input_arg->length;
  while (trimmed_path_end_index > 0 &&
         last_input_arg->name[trimmed_path_end_index - 1] != '/') {
    trimmed_path_end_index--;
  }

  str_data longest_arg_match = {
      .name = malloc(0),
      .length = 0,
  };

  for (int match_idx = 0; match_idx < arg_matches->count; match_idx++) {
    int current_match_len = strlen(arg_matches->names[match_idx]);
    if (longest_arg_match.length < current_match_len) {
      free(longest_arg_match.name);
      longest_arg_match.name = strdup(arg_matches->names[match_idx]);
      longest_arg_match.length = current_match_len;
    }
  }

  str_data autocompleted_arg = {
      .name = calloc((longest_arg_match.length + 1), sizeof(char)),
      .length = last_input_arg->length - trimmed_path_end_index,
  };
  strcat(autocompleted_arg.name, last_input_arg->name + trimmed_path_end_index);

  bool longest_prefix_found = false;
  while (true) {
    for (int match_idx = 0; match_idx < arg_matches->count; match_idx++) {
      if (strncmp(autocompleted_arg.name, arg_matches->names[match_idx],
                  autocompleted_arg.length)) {
        longest_prefix_found = true;
        autocompleted_arg.name[--autocompleted_arg.length] = '\0';
        break;
      }
    }

    if (longest_prefix_found) {
      break;
    }

    autocompleted_arg.name[autocompleted_arg.length] =
        longest_arg_match.name[autocompleted_arg.length];
    autocompleted_arg.length++;
  }

  int result_len = autocompleted_arg.length + trimmed_path_end_index + 2;
  str_data autocompleted_result = {
      .name = calloc(result_len, sizeof(char)),
      .length = 0,
  };
  strncat(autocompleted_result.name, last_input_arg->name,
          trimmed_path_end_index);
  strcat(autocompleted_result.name, autocompleted_arg.name);

  free(autocompleted_arg.name);
  free(longest_arg_match.name);

  autocompleted_result.length = strlen(autocompleted_result.name);
  return autocompleted_result;
}