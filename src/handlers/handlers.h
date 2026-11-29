#include <stdbool.h>
#include "../commands/commands.h"
#include "../utils/utils.h"
#include "job/job.h"

void execute(const args input_args);
void handle_unknown_command(const char *command_name);
void handle_external_command(cmd command, const args input_args,
                             const bool is_forked);
void handle_internal_command(cmd command, const args input_args);
void input(char **input_buffer);
bool escape(const tokenizer_args args, const char *esc_chars);
bool redirect(args input_args);