#pragma once

#include "../commands.h"

extern const internal_cmd INTERNAL_COMMAND_TABLE[internal_command_count];
static const char *PATH_FILE_SEPARATOR = ":";

cmd generate_command(const char *command_name, const origin_name origin,
                     char *path);
cmd find_command(const char *command_name);
