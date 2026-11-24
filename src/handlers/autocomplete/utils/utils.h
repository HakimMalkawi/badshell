#include <stdbool.h>

#include "../../input/input.h"

bool get_has_input_changed(const char *current_input, char **prev_input);
void append_autocompleted_arg(input_data *input_data,
                              const int input_arg_start_index,
                              const char *arg_match, const bool is_unique);
int get_last_input_arg_index(input_data *input_data);