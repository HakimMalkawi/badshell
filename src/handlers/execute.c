#include "handlers.h"
#include "../commands/commands.h"
#include "../commands/utils/utils.h"

void handle_execute(args input_args)
{
    if (input_args.length)
    {
        const cmd command = find_command(input_args.values[0]);

        switch (command.origin)
        {
        case internal_origin:
        {
            switch (command.internal_command->name)
            {
            case echo_command:
            {
                handle_echo_command(input_args.values);
                break;
            }

            case pwd_command:
            {
                handle_pwd_command(false);
                break;
            }

            case cd_command:
            {
                handle_cd_command(input_args);
                break;
            }

            case type_command:
            {
                handle_type_command(input_args);
                break;
            }

            case exit_command:
            {
                exit_with_new_line();
            }
            }
            break;
        }

        case external_origin:
        {
            handle_external_command(command, input_args.values);
            break;
        }

        case unknown_origin:
        {
            handle_unknown_command(command.unknown_command.literal);
            break;
        }
        }
    }
}