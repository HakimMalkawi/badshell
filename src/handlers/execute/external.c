#include <stdio.h>
#include <stdlib.h>
#include <sys/wait.h>
#include <unistd.h>

#include "../handlers.h"

void handle_external_command(const cmd command, const args input_args,
                             const bool is_forked) {
  const pid_t pid = is_forked ? 0 : fork();

  switch (pid) {
  case -1: {
    exit_with_error("Error spawning child process");
    break;
  };

  case 0: {
    args resolved_input_args = {0};
    for (int index = 0; index < input_args.length; index++) {
      char *resolved_arg = resolve_path(input_args.values[index]);
      resolved_input_args.values =
          realloc(resolved_input_args.values,
                  (++resolved_input_args.length + 1) * sizeof(char *));
      resolved_input_args.values[resolved_input_args.length - 1] = resolved_arg;
    }

    resolved_input_args.values[resolved_input_args.length] = NULL;
    if (execv(command.handle_external_command.path,
              resolved_input_args.values) == -1) {
      perror("execv");
      exit_with_error("");
    };

    free_args(&resolved_input_args);
    break;
  }

  default: {
    int status;
    waitpid(pid, &status, 0);

    if (!WIFEXITED(status)) {
      exit_with_error("Child process exited in an unexpected way");
    }
    break;
  }
  }

  free(command.handle_external_command.path);
}