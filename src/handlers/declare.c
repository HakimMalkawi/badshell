#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "handlers.h"

FILE *get_declare_file(void) {
  char *declare_file_path = "~/.declarations";
  char *resolved_declare_file_path = resolve_path(declare_file_path);
  FILE *declare_file = fopen(resolved_declare_file_path, "a+");

  free(resolved_declare_file_path);
  rewind(declare_file);

  return declare_file;
}

args read_declare_file(void) {
  args declarations = {0};

  FILE *declare_file = get_declare_file();
  char declaration_entry[BUFSIZ];
  while (fgets(declaration_entry, BUFSIZ, declare_file)) {
    declaration_entry[strcspn(declaration_entry, "\n")] = '\0';

    declarations.values =
        realloc(declarations.values, (++declarations.length) * sizeof(char *));
    declarations.values[declarations.length - 1] = strdup(declaration_entry);
  };
  fclose(declare_file);

  return declarations;
}

char **split_declaration_entry(char *declaration) {
  int assign_op_idx = strcspn(declaration, "=");
  declaration[assign_op_idx] = '\0';
  return (char *[2]){
      [0] = declaration,
      [1] = &(declaration[assign_op_idx + 1]),
  };
}

char *get_declare_var_val(char *var_name) {
  char *result = strdup("");

  args declarations = read_declare_file();
  for (int index = 0; index < declarations.length; index++) {
    char **declaration_data =
        split_declaration_entry(declarations.values[index]);

    if (!strcmp(declaration_data[0], var_name)) {
      char *declaration_val = strdup(declaration_data[1]);
      free(result);
      result = declaration_val;
    }
  };
  free_args(&declarations);

  return result;
}

void declare(char *var_name, char *var_val) {
  for (int index = 0; index < strlen(var_name); index++) {
    if ((index ? !isalnum(var_name[index]) : !isalpha(var_name[index])) &&
        var_name[index] != '_') {
      printf("declare: `%s=%s': not a valid identifier\n", var_name, var_val);
      return;
    }
  }

  FILE *declare_file = get_declare_file();
  fseek(declare_file, 0, SEEK_END);

  char *declaration = malloc(strlen(var_name) + strlen(var_val) + 3);
  sprintf(declaration, "%s=%s\n", var_name, var_val);
  fwrite(declaration, strlen(declaration), 1, declare_file);

  free(declaration);
  fclose(declare_file);
}

void resolve_declarations(args *input_args) {
  for (int arg_idx = 0; arg_idx < input_args->length; arg_idx++) {
    char *resolved_input_arg = strdup("");
    char *input_arg = input_args->values[arg_idx];
    for (int input_start_idx = 0; input_start_idx < strlen(input_arg);) {
      if (input_arg[input_start_idx] == '$') {
        input_start_idx++;
        int closing_brace_idx =
            input_start_idx + strcspn(input_arg + input_start_idx, "}");

        if (input_arg[input_start_idx] == '{') {
          input_start_idx++;

          if (input_arg[closing_brace_idx] != '}') {
            printf("No closing brace found in arg:%s\n", input_arg);
            return;
          }
        }

        char *current_substring = strndup(input_arg + input_start_idx,
                                          closing_brace_idx - input_start_idx);
        char *resolved_declaration = get_declare_var_val(current_substring);
        resolved_input_arg =
            realloc(resolved_input_arg, (strlen(resolved_input_arg) +
                                         strlen(resolved_declaration) + 1) *
                                            sizeof(char));
        strcat(resolved_input_arg, resolved_declaration);

        free(current_substring);
        free(resolved_declaration);

        input_start_idx = closing_brace_idx + 1;
        continue;
      }

      resolved_input_arg = realloc(
          resolved_input_arg, (strlen(resolved_input_arg) + 2) * sizeof(char));
      int resolved_input_arg_len = strlen(resolved_input_arg);
      resolved_input_arg[resolved_input_arg_len] = input_arg[input_start_idx];
      resolved_input_arg[resolved_input_arg_len + 1] = '\0';
      input_start_idx++;
    }

    free(input_args->values[arg_idx]);
    input_args->values[arg_idx] = resolved_input_arg;
  }

  int new_input_args_len = 0;
  for (int arg_idx = 0; arg_idx < input_args->length; arg_idx++) {
    if (!strlen(input_args->values[arg_idx])) {
      continue;
    }
    char *shifted_input_arg = strdup(input_args->values[arg_idx]);
    free(input_args->values[new_input_args_len]);
    input_args->values[new_input_args_len] = shifted_input_arg;
    new_input_args_len++;
  }

  for (int cutoff_idx = new_input_args_len; cutoff_idx < input_args->length;
       cutoff_idx++) {
    free(input_args->values[cutoff_idx]);
  }

  input_args->length = new_input_args_len;
}