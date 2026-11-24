#include <stdlib.h>
#include <string.h>

#include "find_matches.h"
#include "utils/utils.h"

void find_file_arg_matches(const str_data *last_input_arg,
                           arg_matches_data *arg_matches) {
  int dir_path_end_index = last_input_arg->length - 1;
  while (dir_path_end_index > 0 &&
         last_input_arg->name[dir_path_end_index] != '/') {
    dir_path_end_index--;
  }
  char *const dir_path =
      dir_path_end_index ? strndup(last_input_arg->name, dir_path_end_index + 1)
                         : NULL;
  char *const filename =
      last_input_arg->name + (dir_path_end_index ? dir_path_end_index + 1 : 0);

  arg_matches_data *found_matches = find_substring_matches(dir_path, filename);

  if (!found_matches->count && filename[strlen(filename) - 1] == ' ') {
    found_matches = find_substring_matches(NULL, "");
  }

  for (int found_match_index = 0; found_match_index < found_matches->count;
       found_match_index++) {
    expand_arg_matches(arg_matches);
    arg_matches->names[arg_matches->count++] =
        strdup(found_matches->names[found_match_index]);
  }

  if (dir_path) {
    free(dir_path);
  }
  free_matches(found_matches);
}