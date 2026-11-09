#include <dirent.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "../../../../../commands/utils/utils.h"
#include "../handle_autocomplete.h"
#include "handle_find_matches.h"
#include "utils/utils.h"

static str_data custom_arg = {
    .name = "",
    .length = 0,
};

static int match_against_latest_arg(const struct dirent *match) {
  return match_against_arg(match, &custom_arg);
}

static int handle_sort_matches(const void *match_1, const void *match_2) {
  return strcmp((char *)*(char **)match_1, (char *)*(char **)match_2);
}

void handle_find_exec_arg_matches(arg_matches_data *arg_matches,
                                  const str_data *latest_arg) {
  internal_commands_data internal_commands = {
      .names = malloc(internal_command_count * sizeof(char *)),
      .count = 0,
  };

#define GENERATE_INTERNAL_COMMAND_NAME(NAME)                                   \
  internal_commands.names[internal_commands.count++] = #NAME;
  FOR_COMMAND(GENERATE_INTERNAL_COMMAND_NAME)
#undef GENERATE_INTERNAL_COMMAND_NAME

  for (int command_name_index = 0; command_name_index < internal_commands.count;
       command_name_index++) {
    if (!strncmp(internal_commands.names[command_name_index], latest_arg->name,
                 latest_arg->length)) {
      handle_expand_arg_matches(arg_matches);
      arg_matches->names[arg_matches->count++] =
          strdup(internal_commands.names[command_name_index]);
    }
  }

  char *path = strdup(getenv("PATH"));
  char *path_remainder;
  char *path_token = strtok_r(path, PATH_FILE_SEPARATOR, &path_remainder);

  while (path_token) {
    struct dirent **exec_matches;
    int exec_match_count;
    custom_arg.name = strdup(latest_arg->name);
    custom_arg.length = latest_arg->length;
    exec_match_count =
        scandir(path_token, &exec_matches, match_against_latest_arg, NULL);
    int exec_match_count_cpy = exec_match_count;
    free(custom_arg.name);
    custom_arg.name = NULL;

    while (exec_match_count_cpy > -1 && exec_match_count_cpy--) {
      handle_expand_arg_matches(arg_matches);
      arg_matches->names[arg_matches->count++] =
          strdup(exec_matches[exec_match_count_cpy]->d_name);
    }
    handle_free_dirent_struct(exec_matches, exec_match_count);
    path_token = strtok_r(NULL, PATH_FILE_SEPARATOR, &path_remainder);
  }

  qsort(arg_matches->names, arg_matches->count, sizeof(char *),
        handle_sort_matches);
  handle_dedup_matches(arg_matches);
  free(internal_commands.names);
}