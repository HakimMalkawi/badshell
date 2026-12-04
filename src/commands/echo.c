#include <stdio.h>

#include "commands.h"

void handle_echo_command(char *const *input_arg_values) {
  for (int index = 1; input_arg_values[index] != NULL; index++) {
    if (index > 1) {
      putchar(' ');
    }
    fputs(input_arg_values[index], stdout);
  }
  putchar('\n');
}
