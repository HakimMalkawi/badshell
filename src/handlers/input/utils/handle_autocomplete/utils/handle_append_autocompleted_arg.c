#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "../../../../../commands/utils/utils.h"
#include "../handle_find_matches/utils/utils.h"
#include "utils.h"

void handle_append_autocompleted_arg(input_data *input_data,
                                     const int input_arg_start_index,
                                     const char *arg_match,
                                     const bool is_unique) {
  str_data arg_match_data = {.name = strdup(arg_match),
                             .length = strlen(arg_match)};

  if (is_unique) {
    enforce_filepath_formatting(arg_match_data.name);
  }

  arg_match_data.length = strlen(arg_match_data.name);

  const char *const output_string_format =
      is_unique && arg_match_data.name[arg_match_data.length - 1] != '/' ? "%s "
                                                                         : "%s";
  snprintf(input_data->buffer + input_arg_start_index,
           arg_match_data.length + strlen(output_string_format),
           output_string_format, arg_match_data.name);

  input_data->length = strlen(input_data->buffer);
  input_data->cursor_position = input_data->length;

  free(arg_match_data.name);
}