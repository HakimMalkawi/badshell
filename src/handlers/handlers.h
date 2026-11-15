#include <stdbool.h>
#include "../utils/utils.h"

void input(char **input_buffer);
void execute(const args input_args);
void command(args input_args);
bool escape(const tokenizer_args args, const char *esc_chars);