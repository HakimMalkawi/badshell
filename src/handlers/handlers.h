#include <stdbool.h>
#include "../utils/utils.h"

void handle_input(char **input_buffer);
void handle_execute(const args input_args);
void handle_command(args input_args);
bool handle_escape(const tokenizer_args args, const char *esc_chars);