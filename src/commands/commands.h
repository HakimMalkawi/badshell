#pragma once

#include <stdbool.h>
#include <stddef.h>

#include "../utils/utils.h"

#define FOR_ORIGIN(DO)                                                         \
  DO(internal, cmd_name name;)                                                 \
  DO(external, char *path;)                                                    \
  DO(unknown, )

#define FOR_COMMAND(DO)                                                        \
  DO(cd)                                                                       \
  DO(complete)                                                                 \
  DO(declare)                                                                  \
  DO(echo)                                                                     \
  DO(history)                                                                  \
  DO(exit)                                                                     \
  DO(jobs)                                                                     \
  DO(pwd)                                                                      \
  DO(type)

#define GEN_INTERNAL_COMMAND_NAME(NAME) NAME##_command

typedef enum ORIGIN_NAME {
#define GEN_ORIGIN_NAME(ORIGIN, NAME_PROP_) ORIGIN##_origin,
  FOR_ORIGIN(GEN_ORIGIN_NAME)
} origin_name;
#undef GEN_ORIGIN_NAME

typedef enum INTERNAL_COMMAND_NAME {
#define GEN_INTERNAL_COMMAND_NAME_LIST_ITEM(NAME)                              \
  GEN_INTERNAL_COMMAND_NAME(NAME),
  FOR_COMMAND(GEN_INTERNAL_COMMAND_NAME_LIST_ITEM) internal_command_count
} cmd_name;
#undef GEN_INTERNAL_COMMAND_NAME_LIST_ITEM

#define BASE_COMMAND_PROPS()                                                   \
  const char *literal;                                                         \
  size_t length;

#define GEN_COMMAND_VARIANTS(ORIGIN, ...)                                      \
  typedef struct ORIGIN##_command {                                            \
    BASE_COMMAND_PROPS()                                                       \
    __VA_ARGS__                                                                \
  } ORIGIN##_cmd;

FOR_ORIGIN(GEN_COMMAND_VARIANTS)
#undef BASE_COMMAND_PROPS
#undef GEN_COMMAND_VARIANTS
#undef FOR_ORIGIN

typedef struct command {
  origin_name origin;
  union {
    const internal_cmd *internal_command;
    external_cmd handle_external_command;
    unknown_cmd handle_unknown_command;
  };
} cmd;

void handle_cd_command(const args input_args);
void handle_complete_command(const args input_args);
void handle_declare_command(args input_args);
void handle_echo_command(char *const *input_arg_values);
void handle_history_command(args input_args);
void handle_jobs_command(void);
char *handle_pwd_command(bool should_return_path);
void handle_type_command(const args input_args);
