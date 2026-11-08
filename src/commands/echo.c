#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include <unistd.h>

#include "commands.h"
#include "../utils/utils.h"

void handle_echo_command(char *const *input_arg_values)
{
    size_t alloc_size = sizeof(char);
    char *output_str = calloc(alloc_size, alloc_size);

    for (int input_arg_index = 1; input_arg_values[input_arg_index];)
    {
        const size_t curr_input_arg_len = strlen(input_arg_values[input_arg_index]);
        const size_t prev_output_str_len = (alloc_size / sizeof(char) - 1);
        const size_t SEPARATOR_CHAR_AND_NULL_TERMINATOR = 2;

        alloc_size += (curr_input_arg_len + 1) * sizeof(char);
        if (!(output_str = realloc(output_str, alloc_size)))
        {
            exit_with_error("Failed to expand output string allocation");
        }

        snprintf(output_str + prev_output_str_len, curr_input_arg_len + SEPARATOR_CHAR_AND_NULL_TERMINATOR, "%s ", input_arg_values[input_arg_index++]);
    }

    printf("%s\n", output_str);
    free(output_str);
}