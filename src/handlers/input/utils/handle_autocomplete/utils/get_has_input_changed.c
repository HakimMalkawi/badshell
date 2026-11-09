#include <stdlib.h>
#include <string.h>

#include "utils.h"

bool get_has_input_changed(const char *current_input, char **prev_input) {
  if (!*prev_input) {
    *prev_input = strdup(current_input);
    return true;
  }

  else if (strcmp(current_input, *prev_input)) {
    free(*prev_input);
    *prev_input = strdup(current_input);
    return true;
  }

  return false;
}