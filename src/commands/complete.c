#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>

#include "commands.h"

static char *COMPLETIONS_PATH = "~/.completions";

#define FOR_FLAGS(DO)                                                          \
  DO(p, 'p')                                                                   \
  DO(C, 'C')

#define GEN_FLAG(FLAG) flag_##FLAG

typedef enum {
#define GEN_ENUM_ARG(FLAG, LITERAL) GEN_FLAG(FLAG),
  FOR_FLAGS(GEN_ENUM_ARG) flag_UNKNOWN
#undef GEN_ENUM_ARG
} flags;

flags get_flag_enum_val(char *flag) {
  if (flag[0] != '-') {
    return flag_UNKNOWN;
  }

  switch (flag[1]) {
#define GEN_FLAG_CASE(FLAG, LITERAL)                                           \
  case LITERAL: {                                                              \
    return (flags)GEN_FLAG(FLAG);                                              \
  }
    FOR_FLAGS(GEN_FLAG_CASE)
#undef GEN_FLAG_CASE

  default: {
    return flag_UNKNOWN;
  }
  }
}

flags validate_flag(char *raw_flag) {
  flags flag = get_flag_enum_val(raw_flag);

  if (flag == flag_UNKNOWN) {
    char *error_message = raw_flag[0] != '-'
                              ? "complete: flag format is incorrect. All flags "
                                "should start with \"-\""
                              : "complete: the \"%s\" flag was not recognized!";
    printf(error_message, raw_flag);
  }

  return flag;
}

#undef GEN_FLAG
#undef FOR_FLAGS

void handle_complete_command(const args input_args) {
  flags flag = validate_flag(input_args.values[1]);
  char *completions_path = resolve_path(COMPLETIONS_PATH);
  FILE *completion_file = fopen(completions_path, "a+");
  if (!completion_file) {
    exit_with_error("Something went wrong, I'm genuinely don't feel like "
                    "error handling in this project!");
  }

  switch (input_args.length) {
  case 3: {
    char *command_name = input_args.values[2];
    int command_name_len = strlen(command_name);

    switch (flag) {
    case flag_p: {
      char completion_entry[1000];
      bool match_found = false;
      while (
          fgets(completion_entry, sizeof(completion_entry), completion_file)) {
        char *extracted_completion_command;
        char *extracted_completion_path;
        extracted_completion_command =
            strtok_r(completion_entry, " ", &extracted_completion_path);

        if (!strncmp(extracted_completion_command, command_name,
                     command_name_len)) {
          extracted_completion_path[strlen(extracted_completion_path) - 1] =
              '\0';

          printf("complete -C \'%s\' %s\n", extracted_completion_path,
                 command_name);

          match_found = true;
        }
      }

      if (!match_found) {
        printf("complete: %s: no completion specification\n", command_name);
      }

      break;
    }

    case flag_C: {
      printf("complete: no completion filepath was given\n");
    }

    case flag_UNKNOWN: {
      break;
    }
    }
    break;
  }

  case 4: {
    char *filepath = resolve_path(input_args.values[2]);
    char *command_name = input_args.values[3];

    char *write_buffer =
        calloc(strlen(command_name) + strlen(filepath) + 3, sizeof(char));
    sprintf(write_buffer, "%s %s\n", command_name, filepath);
    fwrite(write_buffer, strlen(write_buffer), 1, completion_file);

    free(filepath);
    free(write_buffer);
    break;
  }

  default: {
    break;
  }
  }

  fclose(completion_file);
  free(completions_path);
}