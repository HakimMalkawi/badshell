#include <stdio.h>

#include "../handlers.h"

void handle_unknown_command(const char *command_name) {
  printf("%s: not found\n", command_name ? command_name : "' '");
}
