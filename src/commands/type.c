#include <stdlib.h>
#include <stdio.h>

#include "commands.h"
#include "utils/utils.h"
#include "../utils/utils.h"

void handle_type_command(const args input_args)
{
    for (int input_arg_index = 1; input_arg_index < input_args.length; ++input_arg_index)
    {
        const char *input_arg = input_args.values[input_arg_index];
        const cmd command = find_command(input_arg);

        switch (command.origin)
        {
        case internal_origin:
            printf("%s is a shell builtin\n", command.internal_command->literal);
            break;

        case external_origin:
            printf("%s is %s\n", command.external_command.literal, command.external_command.path);
            free(command.external_command.path);
            break;

        case unknown_origin:
            handle_unknown_command(input_arg);
            break;
        }
    }
}
