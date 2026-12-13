#include "../handlers.h"

void handle_internal_command(cmd command, const args input_args) {
  switch (command.internal_command->name) {
  case cd_command: {
    handle_cd_command(input_args);
    break;
  }

  case complete_command: {
    handle_complete_command(input_args);
    break;
  }

  case declare_command: {
    handle_declare_command(input_args);
    break;
  }

  case echo_command: {
    handle_echo_command(input_args.values);
    break;
  }

  case history_command: {
    handle_history_command(input_args);
    break;
  }

  case exit_command: {
    exit_with_new_line();
    break;
  }

  case jobs_command: {
    handle_jobs_command();
    break;
  }

  case pwd_command: {
    handle_pwd_command(false);
    break;
  }

  case type_command: {
    handle_type_command(input_args);
    break;
  }

  case internal_command_count: {
    break;
  }
  }
}