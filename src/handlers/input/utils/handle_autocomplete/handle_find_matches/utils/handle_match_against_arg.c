#include <dirent.h>
#include <string.h>

#include "utils.h"

int match_against_arg(const struct dirent *match, const str_data *arg) {
  if (!strcmp(match->d_name, "..") || !strcmp(match->d_name, ".")) {
    return 0;
  }

  return !arg->length || !strncmp(match->d_name, arg->name, arg->length);
}