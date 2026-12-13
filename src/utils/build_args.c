#include <stdlib.h>
#include <string.h>

#include "../handlers/handlers.h"
#include "utils.h"

args build_args(const char *input_buffer) {
  const size_t user_input_len = strlen(input_buffer);

  args args = {
      .length = 0,
      .values = malloc(user_input_len * sizeof(char *)),
  };

  for (int user_input_index = 0; user_input_index < user_input_len;) {
    while (input_buffer[user_input_index] == ' ') {
      ++user_input_index;
    };

    char *arg = malloc(user_input_len * sizeof(char));
    int arg_index = 0;
    while (user_input_index < user_input_len &&
           input_buffer[user_input_index] != ' ') {
#define SINGLE_QOUTE_CHAR '\''
#define DOUBLE_QOUTE_CHAR '\"'
#define BACKSLASH_CHAR '\\'
#define DOUBLE_QOUTE_ESC_CHARS "\"\\$`"

      const tokenizer_args tokenizer_args = {
          .input = input_buffer,
          .input_len = user_input_len,
          .input_idx = &user_input_index,
          .arg = &arg,
          .arg_index = &arg_index,
      };

      switch (input_buffer[user_input_index]) {
      case SINGLE_QOUTE_CHAR: {
        tokenizer(tokenizer_args, SINGLE_QOUTE_CHAR, NULL);
        continue;
      }
      case DOUBLE_QOUTE_CHAR: {
        tokenizer(tokenizer_args, DOUBLE_QOUTE_CHAR, DOUBLE_QOUTE_ESC_CHARS);
        continue;
      }
      case BACKSLASH_CHAR: {
        escape(tokenizer_args, NULL);
        continue;
      }
      }

      arg[arg_index++] = input_buffer[user_input_index++];

#undef SINGLE_QOUTE_CHAR
#undef DOUBLE_QOUTE_CHAR
#undef BACKSLASH_CHAR
#undef DOUBLE_QOUTE_ESC_CHARS
    }

    if (!(arg = realloc(arg, (arg_index + 1) * sizeof(char)))) {
      exit_with_error("Failed shrink reallocation on arg string");
    }

    arg[arg_index] = '\0';
    if (strlen(arg)) {
      args.values[args.length++] = arg;
      continue;
    }
    free(arg);
  }

  if (!(args.values =
            realloc(args.values, (args.length + 1) * sizeof(char *)))) {
    exit_with_error("Failed shrink reallocation on args array");
  }

  resolve_declarations(&args);
  args.values[args.length] = NULL;
  return args;
}

void free_args(const args *input_args) {
  for (int input_arg_index = 0; input_arg_index < input_args->length;
       ++input_arg_index) {
    free(input_args->values[input_arg_index]);
  }
  free(input_args->values);
}