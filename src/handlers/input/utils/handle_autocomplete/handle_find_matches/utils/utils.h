#pragma once

#include "../handle_find_matches.h"

char *enforce_filepath_formatting(char *filepath_name);
int get_filepath_type(const char *filepath);
void handle_dedup_matches(arg_matches_data *arg_matches);
void handle_expand_arg_matches(arg_matches_data *arg_matches);
str_data handle_find_longest_common_prefix(const str_data *latest_arg,
                                           const arg_matches_data *arg_matches);
void handle_free_dirent_struct(struct dirent **dirent_struct, int entry_count);
void handle_free_matches(const arg_matches_data *arg_matches);
int match_against_arg(const struct dirent *match, const str_data *arg);