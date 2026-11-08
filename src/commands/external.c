#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

#include "commands.h"
#include "../utils/utils.h"

void handle_external_command(const cmd command, char *const *input_arg_values)
{
    const pid_t pid = fork();

    switch (pid)
    {
    case -1:
    {
        exit_with_error("Error spawning child process");
        break;
    };

    case 0:
    {
        execv(command.external_command.path, input_arg_values);
        break;
    }

    default:
    {
        int status;

        if (waitpid(pid, &status, 0) == -1)
        {
            exit_with_error("Error when terminating child proceess");
        }

        else if (WIFEXITED(status))
        {
            break;
        }

        exit_with_error("Child process exited in an unexpected way");
    }
    }

    free(command.external_command.path);
}