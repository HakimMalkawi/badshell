#include <stdlib.h>
#include <termios.h>
#include <string.h>
#include <unistd.h>
#include <stdio.h>

#include "handlers.h"
#include "../utils/utils.h"
#include "../commands/commands.h"

static struct
{
    struct termios data;
    bool is_cloned;
} og_term = {
    .data = {},
    .is_cloned = false,
};

void reset_term(void)
{
    tcsetattr(STDIN_FILENO, TCSANOW, &og_term.data);
}

const enum
{
    ENTER = 13,
    NEWLINE = 10,
    BACKSPACE = 127,
    TAB = 9,
    CTRL_C = 3,
    CMD_LEFT = 1,
    CMD_RIGHT = 5,
    ESCAPE_INTRODUCER = 27,
} key_codes;

const enum
{
    ARROW_INTRODUCER = 91,
    UP = 65,
    DOWN = 66,
    RIGHT = 67,
    LEFT = 68,
} arrow__codes;

const enum
{
    OPT_LEFT = 98,
    OPT_RIGHT = 102,
} word_navigation;

void handle_input(const char **buffer)
{
    fflush(stdin);
    fflush(stdout);
    setvbuf(stdin, NULL, _IONBF, BUFSIZ);
    setvbuf(stdout, NULL, _IONBF, BUFSIZ);

    printf("$ ");

    if (!og_term.is_cloned)
    {
        tcgetattr(STDIN_FILENO, &og_term.data);
        og_term.is_cloned = true;
    }
    struct termios term = og_term.data;
    atexit(&reset_term);
    cfmakeraw(&term);
    term.c_oflag |= OPOST | ONLCR;
    tcsetattr(STDIN_FILENO, TCSANOW, &term);

#define INPUT_START_POSITION 3

    struct
    {
        char buffer[BUFSIZ];
        size_t length;
        char current_char;
        unsigned int cursor_position;

    } input = {
        .buffer = {},
        .length = 0,
        .current_char = '\0',
        .cursor_position = 0,
    };

#define MOVE_CURSOR_FORWARDS                  \
    if (input.cursor_position < input.length) \
    {                                         \
        input.cursor_position++;              \
    }

#define MOVE_CURSOR_BACKWARDS      \
    if (input.cursor_position > 0) \
    {                              \
        input.cursor_position--;   \
    }

#define GUARD_AGAINST_OUT_OF_BOUNDS(OP)                                  \
    int next_cursor_position = input.cursor_position;                    \
    next_cursor_position OP;                                             \
    if (next_cursor_position < 0 || next_cursor_position > input.length) \
    {                                                                    \
        break;                                                           \
    }

#define CURSOR_SKIP_WHITESPACE(OP)                         \
    if (input.buffer[input.cursor_position] == ' ')        \
    {                                                      \
        while (input.buffer[input.cursor_position] == ' ') \
        {                                                  \
            GUARD_AGAINST_OUT_OF_BOUNDS(OP)                \
            input.cursor_position OP;                      \
        }                                                  \
    }                                                      \
    while (input.buffer[input.cursor_position] != ' ')     \
    {                                                      \
        GUARD_AGAINST_OUT_OF_BOUNDS(OP)                    \
        input.cursor_position OP;                          \
    }

    while (1)
    {
        if (read(STDIN_FILENO, &input.current_char, 1))
        {
            switch ((int)input.current_char)
            {
            case ESCAPE_INTRODUCER:
            {
                read(STDIN_FILENO, &input.current_char, 1);
                switch ((int)input.current_char)
                {
                case ARROW_INTRODUCER:
                {
                    read(STDIN_FILENO, &input.current_char, 1);
                    switch ((int)input.current_char)
                    {
                    case UP:
                    {
                        break;
                    }

                    case RIGHT:
                    {
                        MOVE_CURSOR_FORWARDS
                        break;
                    }

                    case DOWN:
                    {
                        break;
                    }

                    case LEFT:
                    {

                        MOVE_CURSOR_BACKWARDS
                        break;
                    }
                    }
                    break;
                }

                case OPT_LEFT:
                {
                    CURSOR_SKIP_WHITESPACE(--)
                    break;
                }

                case OPT_RIGHT:
                {
                    CURSOR_SKIP_WHITESPACE(++)
                    break;
                }
                }

                break;
            }

            case CMD_LEFT:
            {
                input.cursor_position = 0;
                break;
            }

            case CMD_RIGHT:
            {
                input.cursor_position = input.length;
                break;
            }

            case ENTER:
            case NEWLINE:

            {
                *buffer = strdup(input.length ? input.buffer : "");
                write(STDOUT_FILENO, "\n", 1);
                return;
            }

            case BACKSPACE:
            {
                if (input.length)
                {
                    for (int index = input.cursor_position - 1; index < input.length; index++)
                    {
                        input.buffer[index] = input.buffer[index + 1];
                    }
                    input.length--;
                    MOVE_CURSOR_BACKWARDS
                }

                break;
            }

            case TAB:
            {
                int argument_index = strcspn(input.buffer, " ");
                if (argument_index < input.length)
                {
                }
                else
                {
                    struct
                    {
                        char **values;
                        size_t count;
                    } internal_command_names = {
                        .values = malloc(BUFSIZ),
                        .count = 0,
                    };

                    struct
                    {
                        char **values;
                        size_t count;
                    } candidates = {
                        .values = malloc(BUFSIZ),
                        .count = 0,
                    };

#define GENERATE_INTERNAL_COMMAND_NAME(NAME) \
    internal_command_names.values[internal_command_names.count++] = #NAME;
                    FOR_COMMAND(GENERATE_INTERNAL_COMMAND_NAME)

                    size_t input_arg_len = strlen(input.buffer);
                    for (int command_name_index = 0; command_name_index < internal_command_names.count; command_name_index++)
                    {
                        if (!strncmp(internal_command_names.values[command_name_index], input.buffer, input_arg_len))
                        {
                            candidates.values[candidates.count++] = internal_command_names.values[command_name_index];
                        }
                    }

                    if (candidates.count = 1)
                    {
                        sprintf(input.buffer, "%s ", candidates.values[0]);
                        input.length = strlen(input.buffer);
                        input.cursor_position = input.length;
                    }

                    else
                    {
                        for (int candidate_index = 0; candidate_index < candidates.count; candidate_index++)
                        {
                            printf("%s \n", candidates.values[candidate_index]);
                        }
                    }

                    free(internal_command_names.values);
                    free(candidates.values);
                }

                break;
            }

            case CTRL_C:
            {
                return exit_with_new_line();
            }

            default:
            {
                for (int index = input.length; index > input.cursor_position; index--)
                {
                    input.buffer[index] = input.buffer[index - 1];
                }

                input.buffer[input.cursor_position] = input.current_char;
                input.cursor_position++;
                input.buffer[++input.length] = '\0';
                break;
            }
            }

            char ansi_clearline[8];
            sprintf(ansi_clearline, "\x1b[%dG\x1b[K", INPUT_START_POSITION);

            char ansi_move_cursor[4 + sizeof(input.cursor_position + INPUT_START_POSITION)];
            sprintf(ansi_move_cursor, "\x1b[%dG", input.cursor_position + INPUT_START_POSITION);

            size_t output_size = input.length + strlen(ansi_clearline) + strlen(ansi_move_cursor) + 1;
            char output_buffer[output_size];
            sprintf(output_buffer, "%s%s%s", ansi_clearline, input.buffer, ansi_move_cursor);
            write(STDOUT_FILENO, output_buffer, output_size);
        }
    }
}

#undef INPUT_START_POSITION
#undef MOVE_CURSOR_FORWARDS
#undef MOVE_CURSOR_BACKWARDS
#undef CURSOR_SKIP_WHITESPACE
#undef GUARD_AGAINST_OUT_OF_BOUNDS
