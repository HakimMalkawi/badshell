#pragma once

#include <stdbool.h>
#include <stdio.h>

#include "../commands/commands.h"
#include "../utils/utils.h"
#include "job/job.h"

typedef struct {
  args **values;
  int length;
} commands_arr;

typedef enum { CUTOFF, READ, WRITE, APPEND, UNKNOWN } history_flag;

void execute(const args input_args);
FILE *get_declare_file(void);
char *get_declare_var_val(char *var_name);
void declare(char *var_name, char *var_val);
void handle_unknown_command(const char *command_name);
void handle_external_command(cmd command, const args input_args,
                             const bool is_forked);
void handle_internal_command(cmd command, const args input_args);
void input(char **input_buffer);
bool escape(const tokenizer_args args, const char *esc_chars);
void pipe_commands(commands_arr *commands, int current_index,
                   int *prev_open_files);
void redirect(args input_args);
void run(const args input_args, const bool is_forked);
args *read_history(void);
void resolve_declarations(args *input_args);
void write_history(args input_args, bool is_single_string);
FILE *get_history_file(bool truncate);