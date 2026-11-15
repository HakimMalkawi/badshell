#include <string.h>

#include "utils.h"

static cmd_name get_internal_command_enum_val(const char *command_name) {
#define GEN_COMPARISONS(NAME)                                                  \
  if (!strcmp(#NAME, command_name)) {                                          \
    return GEN_INTERNAL_COMMAND_NAME(NAME);                                    \
  }

  FOR_COMMAND(GEN_COMPARISONS)
  exit_with_error("Internal name is out of sync");
}

#undef GEN_COMPARISONS

cmd generate_command(const char *command_name, const origin_name origin,
                     char *path) {
#define BASE_COMMAND_PROPS(CAST, ...)                                          \
  (CAST){.literal = command_name, .length = strlen(command_name), __VA_ARGS__}

  cmd command = {.origin = origin};

  switch (command.origin) {
  case internal_origin: {
    command.internal_command =
        &(INTERNAL_COMMAND_TABLE[get_internal_command_enum_val(command_name)]);
    break;
  }

  case external_origin: {
    command.handle_external_command =
        BASE_COMMAND_PROPS(external_cmd, .path = path);
    break;
  }

  case unknown_origin: {
    command.handle_unknown_command = BASE_COMMAND_PROPS(unknown_cmd);
    break;
  }
  }

  return command;
}

#undef BASE_COMMAND_PROPS