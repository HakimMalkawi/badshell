#include <stdlib.h>

#include "../../../../../../commands/utils/utils.h"
#include "utils.h"

void expand_arg_matches(arg_matches_data *arg_matches) {
  if (arg_matches->count == arg_matches->capacity) {
    arg_matches->capacity = arg_matches->capacity ? arg_matches->capacity : 1;
    if (!(arg_matches->names =
              realloc(arg_matches->names,
                      (arg_matches->capacity *= 2) * sizeof(char *)))) {
      exit_with_error("Failed to expand arg_matches.names array");
    }
  }
}
