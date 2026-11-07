#pragma once

#include <stddef.h>

#include "utils.h"

#define FOR_ORIGIN(DO)           \
    DO(internal, cmd_name name;) \
    DO(external, char *path;)    \
    DO(unknown, )

#define FOR_COMMAND(DO) \
    DO(exit)            \
    DO(echo)            \
    DO(pwd)             \
    DO(cd)              \
    DO(type)

#define GEN_INTERNAL_COMMAND_NAME(NAME) NAME##_command

typedef enum ORIGIN_NAME
{
#define GEN_ORIGIN_NAME(ORIGIN, NAME_PROP_) ORIGIN##_origin,
    FOR_ORIGIN(GEN_ORIGIN_NAME)
} origin_name;

typedef enum INTERNAL_COMMAND_NAME
{
#define GEN_INTERNAL_COMMAND_NAME_LIST_ITEM(NAME) GEN_INTERNAL_COMMAND_NAME(NAME),
    FOR_COMMAND(GEN_INTERNAL_COMMAND_NAME_LIST_ITEM)
    internal_command_count
} cmd_name;

#define BASE_COMMAND_PROPS() \
    const char *literal;     \
    size_t length;

#define GEN_COMMAND_VARIANTS(ORIGIN, ...) \
    typedef struct ORIGIN##_command       \
    {                                     \
        BASE_COMMAND_PROPS()              \
        __VA_ARGS__                       \
    } ORIGIN##_cmd;

FOR_ORIGIN(GEN_COMMAND_VARIANTS)

typedef struct command
{
    origin_name origin;
    union
    {
        const internal_cmd *internal_command;
        external_cmd external_command;
        unknown_cmd unknown_command;
    };
} cmd;

cmd generate_command(const char *command_name, origin_name origin, char *path);
cmd find_command(const char *command_name);
void handle_type_command(const args input_args);
void handle_echo_command(char *const *input_arg_values);
void handle_cd_command(const args input_args);
char *handle_pwd_command(bool should_return_path);
void handle_external_command(cmd command, char *const *input_arg_values);
void handle_unknown_command(const char *command_name);

#undef FOR_ORIGIN
#undef GEN_ORIGIN_NAME
#undef GEN_INTERNAL_COMMAND_NAME_LIST_ITEM
#undef BASE_COMMAND_PROPS
#undef GEN_COMMAND_VARIANTS