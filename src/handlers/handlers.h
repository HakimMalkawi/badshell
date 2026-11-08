#include <stdbool.h>
#include "../utils/utils.h"

void handle_input(const char **buffer);
void handle_execute(args input_args);
void handle_command(args input_args);
bool handle_escape(tokenizer_args args, char *esc_chars);