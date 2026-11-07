#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <errno.h>

#include "command.h"
#include "utils.h"

void handle_command(args input_args)
{
  if (input_args.length)
  {
    const cmd command = find_command(input_args.values[0]);

    switch (command.origin)
    {
    case internal_origin:
    {
      switch (command.internal_command->name)
      {
      case echo_command:
      {
        handle_echo_command(input_args.values);
        break;
      }

      case pwd_command:
      {
        handle_pwd_command(false);
        break;
      }

      case cd_command:
      {
        handle_cd_command(input_args);
        break;
      }

      case type_command:
      {
        handle_type_command(input_args);
        break;
      }

      case exit_command:
      {
        exit_with_new_line();
      }
      }
      break;
    }

    case external_origin:
    {
      handle_external_command(command, input_args.values);
      break;
    }

    case unknown_origin:
    {
      handle_unknown_command(command.unknown_command.literal);
      break;
    }
    }
  }
}

int main(int argc, char *argv[])
{
  setbuf(stdout, NULL);

  while (1)
  {
    printf("$ ");

    char raw_input[1024];
    if (!fgets(raw_input, sizeof(raw_input), stdin))
    {
      exit_with_error("Failed to capture user input");
    }
    raw_input[strcspn(raw_input, "\n")] = '\0';

    args input_args = build_args(raw_input);
    int redirect_char_idx = -1;

    for (int arg_idx = 0; arg_idx < input_args.length; arg_idx++)
    {

#define FOR_REDIRECT_CHAR(DO)      \
  DO(">", STDOUT_FILENO, stdout)   \
  DO(">>", STDOUT_FILENO, stdout)  \
  DO("1>", STDOUT_FILENO, stdout)  \
  DO("1>>", STDOUT_FILENO, stdout) \
  DO("2>", STDERR_FILENO, stderr)  \
  DO("2>>", STDOUT_FILENO, stdout)

#define CHECK_REDIRECT_CHAR(REDIRECT_CHAR, STREAM_FILE_DESC, STREAM) \
  if (!strcmp(input_args.values[arg_idx], REDIRECT_CHAR))            \
  {                                                                  \
    if (input_args.length < arg_idx + 1)                             \
    {                                                                \
      exit_with_error("Failed to provide a path");                   \
    }                                                                \
                                                                     \
    redirect_char_idx = arg_idx;                                     \
    break;                                                           \
  }
      FOR_REDIRECT_CHAR(CHECK_REDIRECT_CHAR)
#undef CHECK_REDIRECT_CHAR
    }

    if (redirect_char_idx > -1)
    {
      char *redirect_char = strdup(input_args.values[redirect_char_idx]);
      free(input_args.values[redirect_char_idx]);
      input_args.values[redirect_char_idx] = NULL;
      input_args.length = redirect_char_idx;

      char *redirect_file_path = resolve_path(input_args.values[redirect_char_idx + 1]);
      int WRITE_PERMS = strlen(redirect_char) >= 2 && (char)redirect_char[strlen(redirect_char) - 1] == '>' ? O_APPEND : O_TRUNC;
      int redirect_file = open(redirect_file_path, O_CREAT | O_WRONLY | WRITE_PERMS, S_IRUSR | S_IWUSR | S_IRGRP | S_IWGRP | S_IROTH | S_IWOTH);
      if (redirect_file == -1)
      {
        exit_with_error(errno == ENOENT ? "The file path does not exist" : "Something went wrong when creating a file");
      }

#define REDIRECT_STREAM(REDIRECT_CHAR, STREAM_FILE_DESC, STREAM) \
  if (!strcmp(redirect_char, REDIRECT_CHAR))                     \
  {                                                              \
    fflush(STREAM);                                              \
    int stream_file = dup(STREAM_FILE_DESC);                     \
    dup2(redirect_file, STREAM_FILE_DESC);                       \
    handle_command(input_args);                                  \
    fflush(STREAM);                                              \
    dup2(stream_file, STREAM_FILE_DESC);                         \
                                                                 \
    close(redirect_file);                                        \
    close(stream_file);                                          \
    free(redirect_file_path);                                    \
  }
      FOR_REDIRECT_CHAR(REDIRECT_STREAM)
#undef FOR_REDIRECT_CHAR
#undef REDIRECT_STREAM

      free(redirect_char);
    }

    else
    {
      handle_command(input_args);
    }

    for (int input_arg_index = 0; input_arg_index < input_args.length; ++input_arg_index)
    {
      free(input_args.values[input_arg_index]);
    }
    free(input_args.values);
  }

  return 0;
}