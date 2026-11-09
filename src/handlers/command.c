#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include "handlers.h"

void handle_command(args input_args) {
  int redirect_char_idx = -1;

  for (int arg_idx = 0; arg_idx < input_args.length; arg_idx++) {
#define FOR_REDIRECT_CHAR(DO)                                                  \
  DO(">", STDOUT_FILENO, stdout)                                               \
  DO(">>", STDOUT_FILENO, stdout)                                              \
  DO("1>", STDOUT_FILENO, stdout)                                              \
  DO("1>>", STDOUT_FILENO, stdout)                                             \
  DO("2>", STDERR_FILENO, stderr)                                              \
  DO("2>>", STDERR_FILENO, stdout)

#define CHECK_REDIRECT_CHAR(REDIRECT_CHAR, STREAM_FILE_DESC, STREAM)           \
  if (!strcmp(input_args.values[arg_idx], REDIRECT_CHAR)) {                    \
    if (input_args.length < arg_idx + 1) {                                     \
      exit_with_error("Failed to provide a path");                             \
    }                                                                          \
                                                                               \
    redirect_char_idx = arg_idx;                                               \
    break;                                                                     \
  }
    FOR_REDIRECT_CHAR(CHECK_REDIRECT_CHAR)
#undef CHECK_REDIRECT_CHAR
  }

  if (redirect_char_idx > -1) {
    char *const redirect_char = strdup(input_args.values[redirect_char_idx]);
    free(input_args.values[redirect_char_idx]);
    input_args.values[redirect_char_idx] = NULL;
    input_args.length = redirect_char_idx;

    char *const redirect_file_path =
        resolve_path(input_args.values[redirect_char_idx + 1]);
    const int WRITE_PERMS =
        strlen(redirect_char) >= 2 &&
                (char)redirect_char[strlen(redirect_char) - 1] == '>'
            ? O_APPEND
            : O_TRUNC;
    const int redirect_file =
        open(redirect_file_path, O_CREAT | O_WRONLY | WRITE_PERMS,
             S_IRUSR | S_IWUSR | S_IRGRP | S_IWGRP | S_IROTH | S_IWOTH);
    if (redirect_file == -1) {
      exit_with_error(errno == ENOENT
                          ? "The file path does not exist"
                          : "Something went wrong when creating a file");
    }

#define REDIRECT_STREAM(REDIRECT_CHAR, STREAM_FILE_DESC, STREAM)               \
  if (!strcmp(redirect_char, REDIRECT_CHAR)) {                                 \
    fflush(STREAM);                                                            \
    const int stream_file = dup(STREAM_FILE_DESC);                             \
    dup2(redirect_file, STREAM_FILE_DESC);                                     \
    handle_execute(input_args);                                                \
    fflush(STREAM);                                                            \
    dup2(stream_file, STREAM_FILE_DESC);                                       \
                                                                               \
    close(redirect_file);                                                      \
    close(stream_file);                                                        \
    free(redirect_file_path);                                                  \
  }
    FOR_REDIRECT_CHAR(REDIRECT_STREAM)
#undef FOR_REDIRECT_CHAR
#undef REDIRECT_STREAM

    free(redirect_char);
    return;
  }
  handle_execute(input_args);
}