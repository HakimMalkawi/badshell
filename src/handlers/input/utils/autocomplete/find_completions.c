#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/cdefs.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>

#include "../../../../utils/utils.h"
#include "autocomplete.h"
#include "find_matches/find_matches.h"
#include "find_matches/utils/utils.h"
#include "utils/utils.h"

static char *COMPLETIONS_FILE_PATH = "~/.completions";
static char *COMPLETIONS_OUTPUT_FILE_PATH = "~/.completions_output";

__attribute__((constructor)) void reset_completions() {
  fclose(open_completions_file("w"));
}

args build_completion_args(const char *input) {
  args completion_args = {
      .values = malloc(sizeof(char *) * 5),
      .length = 1,
  };

  int completion_args_len = 0;
  while (completion_args_len < 4) {
    completion_args.values[completion_args_len++] = strdup("");
  }

  int input_len = strlen(input);
  for (int index = 0; index < input_len && completion_args.length < 4;
       index++) {
    if (input[index] == ' ') {
      continue;
    }

    int arg_start_index = index;
    while (input[index] != ' ' && index < input_len) {
      index++;
    }
    free(completion_args.values[completion_args.length]);
    completion_args.values[completion_args.length++] =
        strndup(input + arg_start_index, index - arg_start_index);
  }

  while (completion_args.length < 4) {
    completion_args.values[completion_args.length++] =
        strdup(completion_args.values[1]);
  }

  if (strcmp(completion_args.values[3], completion_args.values[1])) {
    char *last_input_arg = strdup(completion_args.values[2]);
    free(completion_args.values[2]);
    completion_args.values[2] = strdup(completion_args.values[3]);
    free(completion_args.values[3]);
    completion_args.values[3] = last_input_arg;
  }
  completion_args.values[4] = NULL;

  return completion_args;
}

FILE *open_completions_file(char *mode_flag) {
  char *resolved_completions_file_path = resolve_path(COMPLETIONS_FILE_PATH);
  FILE *completions_file = fopen(resolved_completions_file_path, mode_flag);
  free(resolved_completions_file_path);
  return completions_file;
}

void init_completions_env(const char *input) {
  char input_len[sizeof(unsigned int) * sizeof(char *)];
  sprintf(input_len, "%ld", strlen(input));
  setenv("COMP_LINE", input, 1);
  setenv("COMP_POINT", input_len, 1);
}

void find_completions(const char *input_buffer, arg_matches_data *input_args) {
  args completion_args = build_completion_args(input_buffer);

  FILE *completions_file = open_completions_file("r");
  char completion_entry[BUFSIZ];
  char *current_completion_name, *current_completion_exec_file_path,
      *resolved_completion_exec_file_path = NULL;
  while (fgets(completion_entry, BUFSIZ, completions_file)) {
    current_completion_name =
        strtok_r(completion_entry, " ", &current_completion_exec_file_path);
    current_completion_exec_file_path[strcspn(current_completion_exec_file_path,
                                              "\n")] = '\0';
    if (strcmp(current_completion_name, completion_args.values[1])) {
      continue;
    }

    if (resolved_completion_exec_file_path) {
      free(resolved_completion_exec_file_path);
    }
    resolved_completion_exec_file_path =
        resolve_path(current_completion_exec_file_path);
  }
  fclose(completions_file);

  if (!resolved_completion_exec_file_path) {
    free_args(&completion_args);
    return;
  }

  str_data autocompleted_input_arg = {
      .name = strdup(input_buffer),
      .length = strlen(autocompleted_input_arg.name),
  };

  char *resolved_completion_output_path =
      resolve_path(COMPLETIONS_OUTPUT_FILE_PATH);
  FILE *completion_output_file = fopen(resolved_completion_output_path, "w+");

  int stdout_file_no_copy = dup(STDOUT_FILENO);
  fflush(stdout);
  dup2(fileno(completion_output_file), STDOUT_FILENO);

  pid_t completion_proc = fork();
  switch (completion_proc) {
  case -1: {
    exit_with_error(
        "Something went wrong when attempting to spawn child process");
    break;
  }

  case 0: {
    init_completions_env(input_buffer);
    completion_args.values[0] = strdup(resolved_completion_exec_file_path);
    if (execv(resolved_completion_exec_file_path, completion_args.values) ==
        -1) {
      perror("execv");
      exit_with_error("");
    }
    break;
  }

  default: {
    int status;
    waitpid(completion_proc, &status, 0);
    if (!WIFEXITED(status)) {
      exit_with_error("Completion proc exited unexpectedly");
    }

    rewind(completion_output_file);
    char completion_output[BUFSIZ];

    int autocomplete_start_index = strlen(input_buffer);
    char *autocomplete_compare_arg = NULL;
    if (strcmp(completion_args.values[2], completion_args.values[1])) {
      autocomplete_compare_arg = completion_args.values[2];
      while (input_buffer[autocomplete_start_index] == ' ') {
        autocomplete_start_index--;
      }

      while (input_buffer[autocomplete_start_index] != ' ') {
        autocomplete_start_index--;
      }
    }

    while (fgets(completion_output, BUFSIZ, completion_output_file)) {
      completion_output[strcspn(completion_output, "\n")] = '\0';
      if (autocomplete_compare_arg &&
          strncmp(autocomplete_compare_arg, completion_output,
                  strlen(autocomplete_compare_arg))) {
        continue;
      }

      expand_arg_matches(input_args);
      input_args->names[input_args->count++] = strdup(completion_output);
    }
    break;
  }
  }

  dup2(stdout_file_no_copy, STDOUT_FILENO);
  close(stdout_file_no_copy);
  fclose(completion_output_file);

  free(resolved_completion_exec_file_path);
  free(resolved_completion_output_path);
  free_args(&completion_args);

  return;
}