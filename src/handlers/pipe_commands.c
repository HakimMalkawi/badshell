#include <fcntl.h>
#include <stdlib.h>
#include <sys/wait.h>
#include <unistd.h>

#include "handlers.h"

void pipe_commands(commands_arr *commands, int current_index,
                   int *prev_open_files) {

  for (int open_file_idx = 0; open_file_idx < 2; open_file_idx++) {
    if (prev_open_files[open_file_idx] > -1) {
      close(prev_open_files[open_file_idx]);
    }
  }

  int pipe_files[2];
  pipe((int *)(&pipe_files));
  int new_open_files[3] = {
      prev_open_files[2],
      pipe_files[1],
      pipe_files[0],
  };

  pid_t pid = fork();
  switch (pid) {
  case -1: {
    exit_with_error("Error when spawing child proc");
    break;
  }

  case 0: {
    if (current_index + 1 < commands->length) {
      dup2(pipe_files[1], STDOUT_FILENO);
    }
    close(pipe_files[0]);
    close(pipe_files[1]);

    if (prev_open_files[2] > -1) {
      dup2(prev_open_files[2], STDIN_FILENO);
      close(prev_open_files[2]);
    }

    run(*commands->values[current_index], true);
    exit(0);
    break;
  };

  default: {
    if (current_index + 1 < commands->length) {
      pipe_commands(commands, current_index + 1, new_open_files);
    } else {
      close(pipe_files[1]);
    }
    close(pipe_files[0]);

    int status;
    if (waitpid(pid, &status, 0) == -1) {
      exit_with_error("Could not find pid!");
    }

    if (!WIFEXITED(status) && !WIFSIGNALED(status)) {
      exit_with_error("Child exited unexpectedly");
    }

    break;
  }
  }
};