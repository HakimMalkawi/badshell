#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#include "handlers/handlers.h"

int main(int argc, char *argv[]) {
  while (true) {
    char **input_buffer = malloc(BUFSIZ * sizeof(char));
    input(input_buffer);

    const args input_args = build_args(*input_buffer);
    command(input_args);

    free(input_buffer);
    free_input_args(&input_args);
  }

  return 0;
}