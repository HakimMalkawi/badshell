#include <stdio.h>
#include <stdlib.h>

#include "utils/utils.h"
#include "handlers/handlers.h"

int main(int argc, char *argv[])
{

  while (1)
  {
    const char **input = malloc(BUFSIZ * sizeof(char));
    handle_input(input);

    args input_args = build_args(*input);
    handle_command(input_args);

    free(input);
    for (int input_arg_index = 0; input_arg_index < input_args.length; ++input_arg_index)
    {
      free(input_args.values[input_arg_index]);
    }
    free(input_args.values);
  }

  return 0;
}