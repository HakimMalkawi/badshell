#include <stdlib.h>
#include <stdio.h>

#include "utils.h"

[[noreturn]] void exit_with_error(const char *error_message)
{
    if (error_message)
    {
        printf("Error: %s!\n", error_message);
    }
    exit(1);
}
