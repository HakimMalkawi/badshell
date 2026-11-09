#include "../handlers/handlers.h"
#include "utils.h"

void tokenizer(const tokenizer_args args, const char separator,
               const char *esc_chars) {
  ++(*args.input_idx);

  while (args.input[*args.input_idx] != separator &&
         *args.input_idx < args.input_len) {
    if (args.input[*args.input_idx] == '\\' && esc_chars != NULL) {
      handle_escape(args, esc_chars);
      continue;
    }

    (*args.arg)[(*args.arg_index)++] = args.input[(*args.input_idx)++];
  }

  if (args.input[*args.input_idx] != separator) {
    exit_with_error("No closing qoute found");
  }

  ++(*args.input_idx);
}
