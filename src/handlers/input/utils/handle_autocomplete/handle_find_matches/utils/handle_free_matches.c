#include <stdlib.h>

#include "utils.h"

void handle_free_matches(const arg_matches_data *arg_matches) {
  for (int arg_match_index = 0; arg_match_index < arg_matches->count;
       arg_match_index++) {
    free(arg_matches->names[arg_match_index]);
  }
  free(arg_matches->names);
}
