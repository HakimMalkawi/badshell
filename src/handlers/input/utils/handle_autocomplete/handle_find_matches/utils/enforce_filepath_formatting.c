#include <stdlib.h>
#include <string.h>

#include "../../../../../../commands/utils/utils.h"
#include "utils.h"

char *enforce_filepath_formatting(char *filepath_name) {
  const int filepath_type = get_filepath_type(filepath_name);

  if (filepath_type == 1 && filepath_name[strlen(filepath_name) - 1] != '/') {
    if (!(filepath_name = realloc(filepath_name, (strlen(filepath_name) + 2) *
                                                     sizeof(char)))) {
      exit_with_error("Failed to expand filepath_name");
    }
    strcat(filepath_name, "/");
  }

  return filepath_name;
}