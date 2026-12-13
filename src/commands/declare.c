#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "../handlers/handlers.h"
#include "commands.h"

#define DECLARE_OPTION_VAL "p"
void handle_declare_command(args input_args) {
  int declare_cmd_start_idx = 0;
  while (declare_cmd_start_idx < input_args.length) {
    if (!strcmp(input_args.values[declare_cmd_start_idx], "declare")) {
      break;
    }
    declare_cmd_start_idx++;
  }

  if (declare_cmd_start_idx == input_args.length - 1) {
    printf("declare: no argument provided!\n");
    return;
  }

  char *declare_arg = input_args.values[declare_cmd_start_idx + 1];

  bool is_option_flag = declare_arg[0] == '-';
  if (is_option_flag) {
    char *trimmed_option_val = &declare_arg[1];
    bool is_valid_option = !strcmp(trimmed_option_val, DECLARE_OPTION_VAL);
    if (!is_valid_option) {
      printf("Invalid argument provided!: \"%s\"\n", trimmed_option_val);
      return;
    }

    int declared_var_name_idx = declare_cmd_start_idx + 2;
    if (declared_var_name_idx == input_args.length) {
      printf("declare: no argument to \"-p\" option provided!\n");
      return;
    }
    char *declared_var_name = input_args.values[declared_var_name_idx];
    char *declared_var_val = get_declare_var_val(declared_var_name);

    printf(!strlen(declared_var_val) ? "declare: %s: not found\n"
                                     : "declare -- %s=\"%s\"\n",
           declared_var_name, declared_var_val);

    free(declared_var_val);
    return;
  }

  int assign_op_idx = strcspn(declare_arg, "=");
  int declare_arg_len = strlen(declare_arg);
  if (assign_op_idx == declare_arg_len - 1) {
    printf("declare: no assignment operator (\"=\") was found!\n");
    return;
  }
  declare_arg[assign_op_idx] = '\0';

  declare(declare_arg, (&declare_arg[assign_op_idx]) + 1);
}
#undef DECLARE_OPTION_VAL