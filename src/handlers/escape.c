#include <stdlib.h>
#include <stdio.h>
#include <string.h>

#include "handlers.h"

bool handle_escape(tokenizer_args args, char *esc_chars)
{
    bool is_next_char_escapable = false;
    while (true)
    {
        if (esc_chars == NULL)
        {
            is_next_char_escapable = true;
            break;
        }

        for (int esc_char_idx = -1; esc_chars[++esc_char_idx];)
        {
            if (args.input[(*args.input_idx) + 1] == esc_chars[esc_char_idx])
            {
                is_next_char_escapable = true;
                break;
            }
        }

        break;
    }

    if (is_next_char_escapable)
    {
        (*args.arg)[(*args.arg_index)++] = args.input[++(*args.input_idx)];
        (*args.input_idx)++;
        return is_next_char_escapable;
    }

    (*args.arg)[(*args.arg_index)++] = args.input[(*args.input_idx)++];
    return is_next_char_escapable;
}
