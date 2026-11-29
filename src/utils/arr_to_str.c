#include "utils.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "../handlers/find_matches/find_matches.h"

str_data arr_to_str(args array, char *delimiter) {
  str_data result = {
      .length = 0,
      .name = strdup(""),
  };

  char *resolved_delimiter = delimiter ? delimiter : "";
  str_data delimiter_data = {
      .name = resolved_delimiter,
      .length = strlen(resolved_delimiter),
  };

  for (int index = 0; index < array.length; index++) {
    char *current_arr_val = array.values[index];
    if (!current_arr_val) {
      continue;
    }

    int prev_result_len = result.length;
    result.length += (strlen(current_arr_val) + delimiter_data.length);
    result.name = realloc(result.name, (result.length + 1) * sizeof(char));
    sprintf(result.name + prev_result_len, "%s%s", current_arr_val,
            delimiter_data.name);
  }

  return result;
}