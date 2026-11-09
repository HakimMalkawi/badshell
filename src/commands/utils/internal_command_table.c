#include "utils.h"

#define GEN_COMMAND_DATA(NAME)                                                 \
  [NAME##_command] = {                                                         \
      .literal = #NAME,                                                        \
      .name = NAME##_command,                                                  \
      .length = sizeof(#NAME) - 1,                                             \
  },

const internal_cmd INTERNAL_COMMAND_TABLE[internal_command_count] = {
    FOR_COMMAND(GEN_COMMAND_DATA)};

#undef GEN_COMMAND_DATA