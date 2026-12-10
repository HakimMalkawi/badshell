#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "../commands/commands.h"

#define HISTORY_FILE_PATH_ENV "HISTFILE"
#define HISTORY_FILE_PATH "~/.history"
FILE *open_history_file(bool truncate) {
  char *history_file_path_env_val = getenv(HISTORY_FILE_PATH_ENV);
  if (!history_file_path_env_val || !strlen(history_file_path_env_val) ||
      !strcmp(history_file_path_env_val, "/dev/null")) {
    return NULL;
  }

  char *resolved_history_file_path = resolve_path(history_file_path_env_val);
  FILE *history_file =
      fopen(resolved_history_file_path, truncate ? "w+" : "a+");

  free(resolved_history_file_path);
  return history_file;
}

FILE *get_history_file(bool truncate) {
  FILE *history_file = open_history_file(truncate);

  if (!history_file) {
    setenv(HISTORY_FILE_PATH_ENV, HISTORY_FILE_PATH, 1);
    history_file = open_history_file(truncate);
  }

  return history_file;
}
#undef HISTORY_FILE_PATH_ENV
#undef HISTORY_FILE_PATH

args *read_history(void) {
  FILE *history_file = get_history_file(false);

  args *history_entries = calloc(sizeof(*history_entries), 1);
  char *history_entry = calloc(BUFSIZ, sizeof(char));
  rewind(history_file);
  while (fgets(history_entry, BUFSIZ, history_file)) {
    history_entries->values = realloc(
        history_entries->values, ++history_entries->length * sizeof(char *));
    history_entries->values[history_entries->length - 1] =
        strdup(history_entry);
  }

  free(history_entry);
  fclose(history_file);

  return history_entries;
}

void write_history(args input_args, bool is_single_string) {
  FILE *history_file = get_history_file(false);

  for (int index = 0; index < input_args.length; index++) {
    char *input_arg = input_args.values[index];
    fwrite(input_arg, strlen(input_arg), 1, history_file);

    if (!is_single_string && index < input_args.length - 1) {
      fwrite(" ", sizeof(char), 1, history_file);
    }
  }
  if (!is_single_string) {
    fwrite("\n", sizeof(char), 1, history_file);
  }

  fclose(history_file);
};