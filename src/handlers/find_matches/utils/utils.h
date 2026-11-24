#pragma once

#include "../find_matches.h"

char *enforce_filepath_formatting(char *filepath_name);
int get_filepath_type(const char *filepath);
void dedup_matches(arg_matches_data *arg_matches);
void expand_arg_matches(arg_matches_data *arg_matches);
str_data find_longest_common_prefix(const str_data *last_input_arg,
                                    const arg_matches_data *arg_matches);
arg_matches_data *find_substring_matches(const char *dir_path,
                                         const char *substring);
void free_dirent_struct(struct dirent **dirent_struct, int entry_count);
void free_matches(const arg_matches_data *arg_matches);
int match_against_arg(const struct dirent *match, const str_data *arg);