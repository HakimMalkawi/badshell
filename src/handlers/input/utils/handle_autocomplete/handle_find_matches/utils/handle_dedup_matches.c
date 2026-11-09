#include <stdlib.h>
#include <string.h>

#include "utils.h"

void handle_dedup_matches(arg_matches_data *arg_matches) {
  arg_matches_data deduped_arg_matches = {
      .names = malloc(10 * sizeof(char *)),
      .count = 0,
      .capacity = 10,
  };

  for (int match_index = 0; match_index < arg_matches->count; match_index++) {
    handle_expand_arg_matches(&deduped_arg_matches);
    deduped_arg_matches.names[deduped_arg_matches.count++] =
        strdup(arg_matches->names[match_index]);
    while (match_index + 1 < arg_matches->count &&
           !strcmp(arg_matches->names[match_index],
                   arg_matches->names[match_index + 1])) {
      match_index++;
    }
  }

  handle_free_matches(arg_matches);
  *arg_matches = deduped_arg_matches;
}