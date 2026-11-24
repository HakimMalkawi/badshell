#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>

#include "../../commands/utils/utils.h"
#include "../handlers.h"

void run(const args input_args, const bool is_forked) {
  const cmd command = find_command(input_args.values[0]);

  switch (command.origin) {
  case internal_origin: {
    handle_internal_command(command, input_args);
    break;
  }

  case external_origin: {
    handle_external_command(command, input_args, is_forked);
    break;
  }

  case unknown_origin: {
    handle_unknown_command(command.handle_unknown_command.literal);
    break;
  }
  }
}

void execute(const args input_args) {
  if (input_args.length && !redirect(input_args)) {
    args filtered_input_args = {
        .values = malloc(sizeof(char *) * (input_args.length + 1)),
        .length = 0,
    };
    filtered_input_args.values[filtered_input_args.length] = NULL;
    for (int index = 0; index < input_args.length; index++) {
      if (strcmp("&", input_args.values[index])) {
        filtered_input_args.values[filtered_input_args.length++] =
            strdup(input_args.values[index]);
      }
    }
    bool is_job = filtered_input_args.length != input_args.length;
    if (is_job) {
      job(filtered_input_args, &run);
    } else {
      pid_t null;
      run(input_args, false);
    }

    free_args(&filtered_input_args);
  }
}