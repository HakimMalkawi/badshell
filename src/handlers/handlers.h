#include <stdbool.h>
#include "../commands/commands.h"
#include "../utils/utils.h"

void input(char **input_buffer);
void execute(const args input_args);
bool redirect(args input_args);
bool escape(const tokenizer_args args, const char *esc_chars);
void handle_unknown_command(const char *command_name);
void handle_external_command(cmd command, const args input_args);
void handle_internal_command(cmd command, const args input_args);