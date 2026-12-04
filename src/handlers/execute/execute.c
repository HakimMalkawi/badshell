#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>

#include "../handlers.h"

typedef enum { DEFAULT, REDIRECT, JOB, PIPE } execution_type;

void execute(const args input_args) {
  if (input_args.length) {
    execution_type EXECUTION_TYPE = DEFAULT;

    for (int index = 0; index < input_args.length; index++) {
      char *current_input_arg = input_args.values[index];
      if (strcspn(current_input_arg, ">") < strlen(current_input_arg)) {
        EXECUTION_TYPE = REDIRECT;
        break;
      }
      if (!strcmp(current_input_arg, "&")) {
        EXECUTION_TYPE = JOB;
        break;
      }
      if (!strcmp(current_input_arg, "|")) {
        EXECUTION_TYPE = PIPE;
        break;
      }
    }

    switch (EXECUTION_TYPE) {
    case REDIRECT: {
      redirect(input_args);
      break;
    }

    case JOB: {
      args filtered_input_args = {
          .values = malloc(sizeof(char *) * (input_args.length + 1)),
          .length = 0,
      };

      for (int index = 0; index < input_args.length; index++) {
        if (!strcmp("&", input_args.values[index])) {
          break;
        }
        filtered_input_args.values[filtered_input_args.length++] =
            strdup(input_args.values[index]);
      }
      filtered_input_args.values[filtered_input_args.length] = NULL;

      job(filtered_input_args, &run);
      free_args(&filtered_input_args);
      break;
    }

    case PIPE: {
      commands_arr commands = {0};

      args *command = calloc(1, sizeof(args));
      for (int index = 0; index < input_args.length; index++) {
        char *current_arg = input_args.values[index];

        if (strcmp(current_arg, "|")) {
          command->values = realloc(command->values,
                                    (++command->length + 1) * sizeof(char *));
          command->values[command->length - 1] =
              strdup(input_args.values[index]);
        }

        if (command->length &&
            (!strcmp(current_arg, "|") || index == input_args.length - 1)) {
          command->values[command->length] = NULL;
          commands.values = realloc(commands.values,
                                    ((++commands.length + 1) * sizeof(args *)));
          commands.values[commands.length - 1] = command;
          command = calloc(1, sizeof(args));
        }
      }
      if (commands.values) {
        commands.values[commands.length] = NULL;
      }

      int open_files[3] = {-1, -1, -1};
      pipe_commands(&commands, 0, open_files);

      free_args(command);
      free(command);
      for (int index = 0; index < commands.length; index++) {
        free_args(commands.values[index]);
        free(commands.values[index]);
      }
      free(commands.values);
      break;
    }

    default: {
      run(input_args, false);
      break;
    }
    }
  }
}
