#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include "../handlers/handlers.h"
#include "commands.h"

int get_option_str_idx(args input_args) {
  int option_index = -1;

  for (int index = 0; index < input_args.length; index++) {
    if (!(strcmp(input_args.values[index], "history")) &&
        ++index < input_args.length) {
      option_index = index;
      break;
    }
  }

  return option_index;
}

history_flag resolve_history_flag(char *option_str) {
  bool is_option_str_long = strlen(option_str) > 1;
  switch (option_str[0]) {
  case '-': {
    if (!is_option_str_long) {
      return UNKNOWN;
    }

    switch (option_str[1]) {
    case 'r': {
      return READ;
    }
    case 'w': {
      return WRITE;
    }
    case 'a': {
      return APPEND;
    }
    }
  }

  default: {
    return CUTOFF;
  }
  }
};

void print_history(int cutoff_idx) {
  args *history_entries = read_history();
  for (int index =
           (cutoff_idx > -1 ? (history_entries->length - cutoff_idx) : 0);
       index < history_entries->length; index++) {
    printf("    %d  %s", index + 1, history_entries->values[index]);
  }

  free_args(history_entries);
}

void handle_history_command(args input_args) {
  int option_str_idx = get_option_str_idx(input_args);
  if (option_str_idx > -1) {
    char *option_str = input_args.values[option_str_idx];
    history_flag history_flag = resolve_history_flag(option_str);
    switch (history_flag) {
    case CUTOFF: {
      print_history(atoi(option_str));
      break;
    }

    case READ: {
      args arg_history_file_entries = {0};

      char *resolved_arg_history_file_path =
          resolve_path(input_args.values[option_str_idx + 1]);
      FILE *arg_history_file = fopen(resolved_arg_history_file_path, "r");
      char arg_history_file_entry[BUFSIZ];
      rewind(arg_history_file);
      while (fgets(arg_history_file_entry, BUFSIZ, arg_history_file)) {
        arg_history_file_entries.values =
            realloc(arg_history_file_entries.values,
                    ++arg_history_file_entries.length * sizeof(char *));
        arg_history_file_entries.values[arg_history_file_entries.length - 1] =
            strdup(arg_history_file_entry);
      }

      write_history(arg_history_file_entries, true);
      free(resolved_arg_history_file_path);
      free_args(&arg_history_file_entries);
      fclose(arg_history_file);
      break;
    }

    case WRITE: {
      args *history_entries = read_history();
      char *resolved_arg_history_file_path =
          resolve_path(input_args.values[option_str_idx + 1]);
      FILE *arg_history_file = fopen(resolved_arg_history_file_path, "w+");
      for (int index = 0; index < history_entries->length; index++) {
        fwrite(history_entries->values[index],
               (strlen(history_entries->values[index])) * sizeof(char), 1,
               arg_history_file);
      }

      free(resolved_arg_history_file_path);
      free_args(history_entries);
      fclose(arg_history_file);
      break;
    }

    case APPEND: {
      args *history_entries = read_history();
      FILE *history_file = get_history_file(true);

      char *resolved_arg_history_file_path =
          resolve_path(input_args.values[option_str_idx + 1]);
      FILE *arg_history_file = fopen(resolved_arg_history_file_path, "a+");

      char *history_append_prefix = "history -a ";
      int append_start_idx = history_entries->length - 2;
      char prev_history_entry[BUFSIZ];
      rewind(arg_history_file);
      while (fgets(prev_history_entry, BUFSIZ, arg_history_file)) {
        fwrite(prev_history_entry, (strlen(prev_history_entry)) * sizeof(char),
               1, history_file);
      }

      while (append_start_idx > 0) {
        if (!strncmp(history_entries->values[append_start_idx],
                     history_append_prefix, strlen(history_append_prefix))) {
          append_start_idx++;
          break;
        }
        append_start_idx--;
      }

      for (int index = append_start_idx; index < history_entries->length;
           index++) {
        fwrite(history_entries->values[index],
               (strlen(history_entries->values[index])) * sizeof(char), 1,
               history_file);
      }
      rewind(history_file);

      fclose(arg_history_file);
      arg_history_file = fopen(resolved_arg_history_file_path, "w+");
      char new_history_entry[BUFSIZ];
      while (fgets(new_history_entry, BUFSIZ, history_file)) {
        fwrite(new_history_entry, (strlen(new_history_entry)) * sizeof(char), 1,
               arg_history_file);
      }

      free(resolved_arg_history_file_path);
      free_args(history_entries);
      fclose(arg_history_file);
      fclose(history_file);

      break;
    }

    case UNKNOWN:
    default: {
      break;
    }
    }

    return;
  }

  print_history(-1);
}
