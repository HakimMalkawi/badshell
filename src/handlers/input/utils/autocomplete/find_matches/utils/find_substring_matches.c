#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "../../../../../../utils/utils.h"
#include "../find_matches.h"
#include "../utils/utils.h"

static str_data custom_arg = {
    .name = "",
    .length = 0,
};

static int sort_matches(const struct dirent **match_1,
                        const struct dirent **match_2) {
  return strcmp((*match_2)->d_name, (*match_1)->d_name);
}

static int match_against_custom_arg(const struct dirent *match) {
  return match_against_arg(match, &custom_arg);
}

arg_matches_data *find_substring_matches(const char *dir_path,
                                         const char *substring) {
  custom_arg.name = strdup(substring);
  custom_arg.length = strlen(custom_arg.name);
  struct dirent **dir_entries;
  arg_matches_data *arg_matches = malloc(sizeof(arg_matches_data));
  *arg_matches = (arg_matches_data){0};

  char *resolved_path = resolve_path(dir_path ? dir_path : "./");
  int dir_entries_count = scandir(resolved_path, &dir_entries,
                                  &match_against_custom_arg, &sort_matches);
  int dir_entries_count_cpy = dir_entries_count;
  switch (dir_entries_count_cpy) {
  case -1: {
    break;
  }
  case 1: {
    int match_len = strlen(dir_entries[0]->d_name);
    int index_offset = dir_path ? strlen(dir_path) : 0;
    char *autocompleted_path_name =
        malloc((index_offset + match_len + 1) * sizeof(char));

    sprintf(autocompleted_path_name, "%s%s", dir_path ? dir_path : "",
            dir_entries[dir_entries_count_cpy - 1]->d_name);

    expand_arg_matches(arg_matches);
    arg_matches->names[arg_matches->count++] = strdup(autocompleted_path_name);
    free(autocompleted_path_name);
    break;
  }

  default: {
    while (dir_entries_count_cpy--) {
      expand_arg_matches(arg_matches);
      arg_matches->names[arg_matches->count++] =
          strdup(dir_entries[dir_entries_count_cpy]->d_name);
    }
    break;
  }
  }

  free_dirent_struct(dir_entries, dir_entries_count);
  free(custom_arg.name);
  free(resolved_path);
  return arg_matches;
}