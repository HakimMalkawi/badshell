#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>

#include "../commands/utils/utils.h"
#include "handlers.h"

void run(const args input_args, const bool is_forked) {
  write_history(input_args, false);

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