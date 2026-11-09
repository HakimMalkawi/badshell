#pragma once

#include <stdbool.h>
#include <termios.h>

#include "../input.h"

void handle_autocomplete(input_data *input_data);
void handle_delete_in_cursor_place(input_data *input_data);
void handle_jump_navigation(input_data *input_data,
                            jump_navigation_codes jump_navigation_codes);
void handle_reprint_output_line(const input_data *input_data);
void handle_submit(const input_data *input_data, char **output_buffer);
void handle_write_in_cursor_place(input_data *input_data);
void initialize_termios_config(struct termios *current_termios_config);
void move_cursor_backwards(input_data *input_data);
void move_cursor_forwards(input_data *input_data);
size_t read_next_char(input_data *input_data);
