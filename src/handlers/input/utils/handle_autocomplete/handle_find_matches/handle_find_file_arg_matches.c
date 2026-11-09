#include <dirent.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include "../../../../../utils/utils.h"
#include "handle_find_matches.h"
#include "utils/utils.h"

static str_data custom_arg = {
    .name = "",
    .length = 0,
};

static int handle_sort_matches(const struct dirent **match_1,
                               const struct dirent **match_2) {
  return strcmp((*match_2)->d_name, (*match_1)->d_name);
}

static int match_against_custom_arg(const struct dirent *match) {
  return match_against_arg(match, &custom_arg);
}

void handle_find_file_arg_matches(arg_matches_data *arg_matches,
                                  const str_data *latest_arg,
                                  int *input_arg_start_index) {
  str_data resolved_latest_arg = {
      .name = resolve_path(latest_arg->name),
      .length = latest_arg->length,
  };

  const int filepath_type = get_filepath_type(resolved_latest_arg.name);
  if (filepath_type > -1) {
    if (strcmp(resolved_latest_arg.name, latest_arg->name)) {
      arg_matches->names[arg_matches->count++] = resolved_latest_arg.name;
      return;
    }
  }

  int trimmed_dir_index = resolved_latest_arg.length - 1;
  while (trimmed_dir_index > 0 &&
         resolved_latest_arg.name[trimmed_dir_index] != '/') {
    trimmed_dir_index--;
  }

  if (trimmed_dir_index > 0) {
    char *const trimmed_dir_path =
        strndup(resolved_latest_arg.name, trimmed_dir_index);
    custom_arg.name = strdup(resolved_latest_arg.name + trimmed_dir_index + 1);
    custom_arg.length = strlen(custom_arg.name);
    struct dirent **trimmed_dir_entries;
    int trimmed_dir_entries_count =
        scandir(trimmed_dir_path, &trimmed_dir_entries,
                &match_against_custom_arg, &handle_sort_matches);
    int trimmed_dir_entries_count_cpy = trimmed_dir_entries_count;

    switch (trimmed_dir_entries_count_cpy) {
    case -1: {
      break;
    }
    case 1: {
      char *autocomplete_path_name = malloc(
          (strlen(trimmed_dir_path) +
           strlen(
               trimmed_dir_entries[trimmed_dir_entries_count_cpy - 1]->d_name) +
           2) *
          sizeof(char));
      sprintf(autocomplete_path_name, "%s/%s", trimmed_dir_path,
              trimmed_dir_entries[trimmed_dir_entries_count_cpy - 1]->d_name);
      free(resolved_latest_arg.name);
      resolved_latest_arg.name = autocomplete_path_name;
      resolved_latest_arg.length = strlen(resolved_latest_arg.name);
      arg_matches->names[arg_matches->count++] =
          strdup(resolved_latest_arg.name);
      break;
    }

    default: {
      while (trimmed_dir_entries_count_cpy--) {
        handle_expand_arg_matches(arg_matches);
        arg_matches->names[arg_matches->count++] =
            strdup(trimmed_dir_entries[trimmed_dir_entries_count_cpy]->d_name);
      }
      break;
    }
    }

    handle_free_dirent_struct(trimmed_dir_entries, trimmed_dir_entries_count);
    free(trimmed_dir_path);
    free(custom_arg.name);

    if (arg_matches->count) {
      free(resolved_latest_arg.name);
      return;
    }
  }

  custom_arg.name = strdup(resolved_latest_arg.name);
  custom_arg.length = resolved_latest_arg.length;

  struct dirent **cwd_matches;
  int cwd_match_count = scandir(".", &cwd_matches, &match_against_custom_arg,
                                &handle_sort_matches);
  int cwd_match_count_cpy = cwd_match_count;
  while (cwd_match_count > -1 && cwd_match_count--) {
    arg_matches->names[arg_matches->count++] =
        strdup(cwd_matches[cwd_match_count]->d_name);
  }
  handle_free_dirent_struct(cwd_matches, cwd_match_count_cpy);

  if (cwd_match_count_cpy <= 0) {
    custom_arg.length = 0;
    struct dirent **cwd_all_entries;
    int cwd_all_entries_count = scandir(
        ".", &cwd_all_entries, &match_against_custom_arg, &handle_sort_matches);

    switch (cwd_all_entries_count) {
    case 1: {
      arg_matches->names[arg_matches->count++] =
          strdup(cwd_all_entries[cwd_all_entries_count - 1]->d_name);
      *input_arg_start_index += latest_arg->length;
      break;
    }

    default: {
      int cwd_all_entries_count_cpy = cwd_all_entries_count;
      while (cwd_all_entries_count_cpy > -1 && cwd_all_entries_count_cpy--) {
        handle_expand_arg_matches(arg_matches);
        arg_matches->names[arg_matches->count++] =
            strdup(cwd_all_entries[cwd_all_entries_count_cpy]->d_name);
      }
      break;
    }
    }
    handle_free_dirent_struct(cwd_all_entries, cwd_all_entries_count);
  }

  free(resolved_latest_arg.name);
  free(custom_arg.name);
}
