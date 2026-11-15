#include <stdlib.h>
#include <string.h>

#include "../../../../../../commands/utils/utils.h"
#include "utils.h"

char *enforce_filepath_formatting(char *subpath) {
  const int filepath_type = get_filepath_type(subpath);

  if (filepath_type == 1 && subpath[strlen(subpath) - 1] != '/') {
    if (!(subpath = realloc(subpath, (strlen(subpath) + 2) * sizeof(char)))) {
      exit_with_error("Failed to expand subpath");
    }
    strcat(subpath, "/");
  }

  return subpath;
}