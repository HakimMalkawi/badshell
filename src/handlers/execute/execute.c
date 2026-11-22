#include "../../commands/utils/utils.h"
#include "../handlers.h"

void execute(const args input_args) {
  if (redirect(input_args) && input_args.length) {
    const cmd command = find_command(input_args.values[0]);

    switch (command.origin) {
    case internal_origin: {
      handle_internal_command(command, input_args);
      break;
    }

    case external_origin: {
      handle_external_command(command, input_args);
      break;
    }

    case unknown_origin: {
      handle_unknown_command(command.handle_unknown_command.literal);
      break;
    }
    }
  }
}